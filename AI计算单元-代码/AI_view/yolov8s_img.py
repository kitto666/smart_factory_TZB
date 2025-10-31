from multiprocessing import Process, Pipe
import cv2
import numpy as np
import time
import datetime
import threading
import os
import sys
import serial
import serial.tools.list_ports
import pymycobot
from packaging import version
import platform
import matplotlib.pyplot as plt
from matplotlib.backends.backend_agg import FigureCanvasAgg
import matplotlib
from matplotlib.ticker import MaxNLocator
from rknnlite.api import RKNNLite

# 设置matplotlib不使用交互后端，避免显示问题
matplotlib.use('Agg')

# 版本控制
MAX_REQUIRE_VERSION = '3.9.1'
current_version = pymycobot.__version__
print(f'current pymycobot library version: {current_version}')
if version.parse(current_version) > version.parse(MAX_REQUIRE_VERSION):
    from pymycobot.ultraArmP340 import ultraArmP340

    class_name = 'new'
else:
    from pymycobot.ultraArm import ultraArm

    class_name = 'old'
    print(
        "Note: This class is no longer maintained since v3.6.0, please refer to the project documentation: https://github.com/elephantrobotics/pymycobot/blob/main/README.md")

IS_CV_4 = cv2.__version__[0] == '4'
__version__ = "1.0"  # Adaptive seeed
CLASSES = ['energy label', 'level 1', 'level 2', 'level 3']

# 全局变量存储窗口尺寸
window_width, window_height = 1920, 1080  # 初始窗口大小
RKNN_MODEL = "./model/best.rknn"
OBJ_THRESH = 0.45
NMS_THRESH = 0.45
MODEL_SIZE = (640, 640)
color_palette = np.random.uniform(0, 255, size=(len(CLASSES), 3))


class Object_detect():
    def __init__(self, model ,camera_x=255, camera_y=-10):

        self.rknn_lite=model
        super(Object_detect, self).__init__()
        self.ua = None  # 机械臂实例
        self.plist = ['/dev/ttyUSB0']

        # 机械臂移动角度
        self.move_angles = [
            [0.0, 0.0, 0.0],  # 初始位置
            [25.55, 0.0, 15.24],  # 等待位置
            [0.0, 14.32, 0.0],  # 抓取准备位置
        ]

        self.energy_level_coords = {
            "level 1": [260, -260, 55],  # 1级区域
            "level 2": [40, -280, 50.44],  # 2级区域
            "level 3": [40, 260, 40],  # 3级区域
            "energy label": [40, -280, 53.45],  # 预备区域
        }

        # 通用参数
        self.x1 = self.x2 = self.y1 = self.y2 = 0
        self.cache_x = self.cache_y = 0
        self.sum_x1 = self.sum_x2 = self.sum_y2 = self.sum_y1 = 0
        self.camera_x, self.camera_y = camera_x, camera_y
        self.c_x, self.c_y = 0, 0
        self.ratio = 0

        # 添加计数变量
        self.counts = {
            "level 1": 0,
            "level 2": 0,
            "level 3": 0
        }
        # 用于防止重复计数的标志
        self.counted = False

    def sigmoid(self,x):
        return 1 / (1 + np.exp(-x))

    def letter_box(self,im, new_shape, pad_color=(0, 0, 0), info_need=False):
        shape = im.shape[:2]
        if isinstance(new_shape, int):
            new_shape = (new_shape, new_shape)

        r = min(new_shape[0] / shape[0], new_shape[1] / shape[1])
        ratio = r
        new_unpad = int(round(shape[1] * r)), int(round(shape[0] * r))
        dw, dh = new_shape[1] - new_unpad[0], new_shape[0] - new_unpad[1]

        dw /= 2
        dh /= 2

        if shape[::-1] != new_unpad:
            im = cv2.resize(im, new_unpad, interpolation=cv2.INTER_LINEAR)
        top, bottom = int(round(dh - 0.1)), int(round(dh + 0.1))
        left, right = int(round(dw - 0.1)), int(round(dw + 0.1))
        im = cv2.copyMakeBorder(im, top, bottom, left, right, cv2.BORDER_CONSTANT, value=pad_color)

        if info_need:
            return im, ratio, (dw, dh)
        else:
            return im

    def filter_boxes(self,boxes, box_confidences, box_class_probs):
        box_confidences = box_confidences.reshape(-1)
        candidate, class_num = box_class_probs.shape

        class_max_score = np.max(box_class_probs, axis=-1)
        classes = np.argmax(box_class_probs, axis=-1)

        _class_pos = np.where(class_max_score * box_confidences >= OBJ_THRESH)
        scores = (class_max_score * box_confidences)[_class_pos]

        boxes = boxes[_class_pos]
        classes = classes[_class_pos]

        return boxes, classes, scores

    def nms_boxes(self,boxes, scores):
        x = boxes[:, 0]
        y = boxes[:, 1]
        w = boxes[:, 2] - boxes[:, 0]
        h = boxes[:, 3] - boxes[:, 1]

        areas = w * h
        order = scores.argsort()[::-1]

        keep = []
        while order.size > 0:
            i = order[0]
            keep.append(i)

            xx1 = np.maximum(x[i], x[order[1:]])
            yy1 = np.maximum(y[i], y[order[1:]])
            xx2 = np.minimum(x[i] + w[i], x[order[1:]] + w[order[1:]])
            yy2 = np.minimum(y[i] + h[i], y[order[1:]] + h[order[1:]])

            w1 = np.maximum(0.0, xx2 - xx1 + 0.00001)
            h1 = np.maximum(0.0, yy2 - yy1 + 0.00001)
            inter = w1 * h1

            ovr = inter / (areas[i] + areas[order[1:]] - inter)
            inds = np.where(ovr <= NMS_THRESH)[0]
            order = order[inds + 1]
        keep = np.array(keep)
        return keep

    def softmax(self,x, axis=None):
        x = x - x.max(axis=axis, keepdims=True)
        y = np.exp(x)
        return y / y.sum(axis=axis, keepdims=True)

    def dfl(self, position):
        n, c, h, w = position.shape
        p_num = 4
        mc = c // p_num
        y = position.reshape(n, p_num, mc, h, w)
        y = self.softmax(y, 2)
        acc_metrix = np.array(range(mc), dtype=float).reshape(1, 1, mc, 1, 1)
        y = (y * acc_metrix).sum(2)
        return y

    def box_process(self, position):
        grid_h, grid_w = position.shape[2:4]
        col, row = np.meshgrid(np.arange(0, grid_w), np.arange(0, grid_h))
        col = col.reshape(1, 1, grid_h, grid_w)
        row = row.reshape(1, 1, grid_h, grid_w)
        grid = np.concatenate((col, row), axis=1)
        stride = np.array([MODEL_SIZE[1] // grid_h, MODEL_SIZE[0] // grid_w]).reshape(1, 2, 1, 1)

        position = self.dfl(position)
        box_xy = grid + 0.5 - position[:, 0:2, :, :]
        box_xy2 = grid + 0.5 + position[:, 2:4, :, :]
        xyxy = np.concatenate((box_xy * stride, box_xy2 * stride), axis=1)

        return xyxy

    def post_process(self, input_data):
        boxes, scores, classes_conf = [], [], []
        default_branch = 3
        pair_per_branch = len(input_data) // default_branch

        for i in range(default_branch):
            boxes.append(self.box_process(input_data[pair_per_branch * i]))
            classes_conf.append(input_data[pair_per_branch * i + 1])
            scores.append(np.ones_like(input_data[pair_per_branch * i + 1][:, :1, :, :], dtype=np.float32))

        def sp_flatten(_in):
            ch = _in.shape[1]
            _in = _in.transpose(0, 2, 3, 1)
            return _in.reshape(-1, ch)

        boxes = [sp_flatten(_v) for _v in boxes]
        classes_conf = [sp_flatten(_v) for _v in classes_conf]
        scores = [sp_flatten(_v) for _v in scores]

        boxes = np.concatenate(boxes)
        classes_conf = np.concatenate(classes_conf)
        scores = np.concatenate(scores)

        boxes, classes, scores = self.filter_boxes(boxes, scores, classes_conf)

        nboxes, nclasses, nscores = [], [], []
        for c in set(classes):
            inds = np.where(classes == c)
            b = boxes[inds]
            c = classes[inds]
            s = scores[inds]
            keep = self.nms_boxes(b, s)

            if len(keep) != 0:
                nboxes.append(b[keep])
                nclasses.append(c[keep])
                nscores.append(s[keep])

        if not nclasses and not nscores:
            return None, None, None

        boxes = np.concatenate(nboxes)
        classes = np.concatenate(nclasses)
        scores = np.concatenate(nscores)

        return boxes, classes, scores

    def draw_detections(self,img, left, top, right, bottom, score, class_id):
        color = color_palette[class_id]
        cv2.rectangle(img, (int(left), int(top)), (int(right), int(bottom)), color, 2)

        label = f"{CLASSES[class_id]}: {score:.2f}"
        (label_width, label_height), _ = cv2.getTextSize(label, cv2.FONT_HERSHEY_SIMPLEX, 0.5, 1)

        label_x = left
        label_y = top - 10 if top - 10 > label_height else top + 10

        cv2.rectangle(img, (label_x, label_y - label_height),
                      (label_x + label_width, label_y + label_height), color, cv2.FILLED)
        cv2.putText(img, label, (label_x, label_y),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 0, 0), 1, cv2.LINE_AA)

    def scale_coords(self,boxes, img_shape, pad_shape, ratio, pad):
        # 将boxes从pad_shape缩放回img_shape
        boxes[:, [0, 2]] = (boxes[:, [0, 2]] - pad[0]) / ratio  # x坐标
        boxes[:, [1, 3]] = (boxes[:, [1, 3]] - pad[1]) / ratio  # y坐标

        # 裁剪坐标到图像边界内
        boxes[:, [0, 2]] = boxes[:, [0, 2]].clip(0, img_shape[1])  # width
        boxes[:, [1, 3]] = boxes[:, [1, 3]].clip(0, img_shape[0])  # height
        return boxes

    def get_infer_img(self, img_src):
        img_shape = img_src.shape[:2]  # (height, width)

        # LetterBox处理并获取填充参数
        img_padded, ratio, pad = self.letter_box(
            im=img_src.copy(),
            new_shape=MODEL_SIZE,
            pad_color=(0, 0, 0),
            info_need=True
        )

        img_padded = cv2.cvtColor(img_padded, cv2.COLOR_BGR2RGB)
        input_tensor = np.expand_dims(img_padded, axis=0).astype(np.uint8)

        # 推理
        outputs = self.rknn_lite.inference([input_tensor])

        # 后处理
        boxes, classes, scores = self.post_process(outputs)

        # 绘制结果
        img_det = img_src.copy()
        if boxes is not None:
            # 将坐标转换回原图尺寸
            boxes = self.scale_coords(boxes, img_shape, MODEL_SIZE, ratio, pad)

            for box, score, cl in zip(boxes, scores, classes):
                left, top, right, bottom = map(int, box)
                self.draw_detections(img_det, left, top, right, bottom, score, cl)
        return img_det

    def get_infer_data(self, img_src):
        img_shape = img_src.shape[:2]  # (height, width)

        # LetterBox处理并获取填充参数
        img_padded, ratio, pad = self.letter_box(
            im=img_src.copy(),
            new_shape=MODEL_SIZE,
            pad_color=(0, 0, 0),
            info_need=True
        )

        img_padded = cv2.cvtColor(img_padded, cv2.COLOR_BGR2RGB)
        input_tensor = np.expand_dims(img_padded, axis=0).astype(np.uint8)

        # 推理
        outputs = self.rknn_lite.inference([input_tensor])

        # 后处理
        boxes, classes, scores = self.post_process(outputs)

        result = []

        if boxes is not None:
            # 将坐标转换回原图尺寸
            boxes = self.scale_coords(boxes, img_shape, MODEL_SIZE, ratio, pad)

            for box, score, cl in zip(boxes, scores, classes):
                left, top, right, bottom = map(int, box)
                bo = 0
                if cl != 0:
                    result.append(left)
                    result.append(top)
                    result.append(right)
                    result.append(bottom)
                    result.append(cl)
                    result.append(score)
                    return result
        return None



    # 吸泵控制
    def pump_on(self):
        self.ua.set_gpio_state(0)

    def pump_off(self):
        self.ua.set_gpio_state(1)

    # 根据能耗等级移动机械臂
    def move(self, x, y, level):
        # 映射等级到目标坐标（默认预备区域）
        target = self.energy_level_coords.get(level, self.energy_level_coords["energy label"])
        print(f"Moving to {level} area: {target}")

        # 执行抓取动作
        self.ua.set_angles(self.move_angles[2], 150)
        time.sleep(0.5)
        self.ua.set_coords([x, -y, 65.51], 150)  # 调整高度适应实际场景
        time.sleep(0.5)
        self.ua.set_coords([x, -y, 20], 150)
        time.sleep(1)

        self.pump_on()
        time.sleep(0.5)
        self.ua.set_angles(self.move_angles[0], 150)
        time.sleep(0.5)
        self.ua.set_coords(target, 150)
        time.sleep(1)
        self.pump_off()
        time.sleep(1.5)
        self.ua.set_angles(self.move_angles[1], 150)
        time.sleep(0.5)


        # 移动完成后更新计数
        if level in self.counts:
            self.counts[level] += 1
            self.counted = True

    # 判断是否抓取（基于等级）
    def decide_move(self, x, y, level):
        # 过滤微小移动（防抖）
        print(999)
        if (abs(x - self.cache_x) + abs(y - self.cache_y)) / 2 > 5:
            self.cache_x, self.cache_y = x, y
            return
        else:
            self.cache_x = self.cache_y = 0
            self.counted = False  # 重置计数标志
            self.move(x, y, level)


            # 机械臂初始化

    def run(self):
        if class_name == 'old':
            self.ua = ultraArm(self.plist[0], 115200)
        else:
            self.ua = ultraArmP340(self.plist[0], 115200)
        self.ua.go_zero()
        self.ua.set_angles([25.55, 0.0, 15.24], 50)
        time.sleep(3)


    # 计算真实坐标
    def get_position(self, x, y):
        return (
            (y - self.c_y) * self.ratio + self.camera_x - 30,  # 调整坐标误差-30
            (x - self.c_x) * self.ratio + self.camera_y  # 调整坐标误差
        )

    # 图像预处理
    def transform_frame(self, frame):
        frame = cv2.resize(frame, (0, 0), fx=1.5, fy=1.5, interpolation=cv2.INTER_CUBIC)
        if self.x1 != self.x2:
            frame = frame[int(self.y2 * 0.2):int(self.y1 * 1.15), int(self.x1 * 0.4):int(self.x2 * 1.15)]
        return frame

