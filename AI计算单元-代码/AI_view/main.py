import sys
import cv2
import numpy as np
from PyQt5.QtWidgets import QApplication, QLabel, QWidget, QVBoxLayout, QHBoxLayout, QSpacerItem, QSizePolicy, QFrame
from PyQt5.QtGui import QPixmap, QImage, QFont, QPainter, QPen, QBrush, QLinearGradient, QRadialGradient, QColor, \
    QPainterPath
from PyQt5.QtCore import Qt, QTimer, QPropertyAnimation, QEasingCurve, pyqtProperty, QRect, QPoint
from matplotlib.backends.backend_qt5agg import FigureCanvasQTAgg as FigureCanvas
from matplotlib.figure import Figure
from yolov8s_img import Object_detect, CLASSES, RKNN_MODEL
from rknnlite.api import RKNNLite
import matplotlib
from matplotlib.ticker import MaxNLocator
import time
import matplotlib.pyplot as plt
from matplotlib import rcParams

rcParams['font.sans-serif'] = ['Noto Sans CJK SC', 'WenQuanYi Zen Hei', 'AR PL UMing CN']
rcParams['axes.unicode_minus'] = False
matplotlib.use('Agg')

COLORS = {
    'bg_primary': '#0a0a0a',
    'bg_secondary': '#1a1a2e',
    'bg_tertiary': '#16213e',
    'accent_cyan': '#00d4ff',
    'accent_blue': '#0066ff',
    'accent_purple': '#7b2cbf',
    'accent_pink': '#ff006e',
    'accent_green': '#00ff88',
    'accent_orange': '#ff7b00',
    'text_primary': '#ffffff',
    'text_secondary': '#b0b0b0',
    'glow_cyan': '#00d4ff80',
    'glow_blue': '#0066ff80',
    'warning': '#ff4757',
    'success': '#2ed573'
}
ENERGY_COLORS = {
    'level 1': '#1B6919',
    'level 2': '#4DB950',
    'level 3': '#EE1C2C',
    'energy label': '#00d4ff'
}
try:
    CLASSES = CLASSES
except Exception:
    CLASSES = ['energy label', 'level 1', 'level 2', 'level 3']


class AnimatedLabel(QLabel):

    def __init__(self, text="", parent=None):
        super().__init__(text, parent)
        self._glow_radius = 0
        self.animation = QPropertyAnimation(self, b"glow_radius")
        self.animation.setDuration(2000)
        self.animation.setEasingCurve(QEasingCurve.InOutSine)
        self.animation.setStartValue(0)
        self.animation.setEndValue(20)
        self.animation.setLoopCount(-1)

    @pyqtProperty(int)
    def glow_radius(self):
        return self._glow_radius

    @glow_radius.setter
    def glow_radius(self, radius):
        self._glow_radius = radius
        self.update()

    def start_glow(self):
        self.animation.start()

    def stop_glow(self):
        self.animation.stop()


class HolographicFrame(QFrame):

    def __init__(self, parent=None):
        super().__init__(parent)
        self.setFrameStyle(QFrame.NoFrame)
        self._border_glow = 0
        self.border_animation = QPropertyAnimation(self, b"border_glow")
        self.border_animation.setDuration(3000)
        self.border_animation.setEasingCurve(QEasingCurve.InOutSine)
        self.border_animation.setStartValue(0)
        self.border_animation.setEndValue(255)
        self.border_animation.setLoopCount(-1)
        self.border_animation.start()

    @pyqtProperty(int)
    def border_glow(self):
        return self._border_glow

    @border_glow.setter
    def border_glow(self, value):
        self._border_glow = value
        self.update()

    def paintEvent(self, event):
        painter = QPainter(self)
        painter.setRenderHint(QPainter.Antialiasing)

        # 全息边框效果
        rect = self.rect().adjusted(2, 2, -2, -2)

        # 外发光
        glow_color = QColor(COLORS['accent_cyan'])
        glow_color.setAlpha(self._border_glow // 3)
        painter.setPen(QPen(glow_color, 4))
        painter.drawRoundedRect(rect.adjusted(-2, -2, 2, 2), 10, 10)

        # 主边框
        border_color = QColor(COLORS['accent_cyan'])
        border_color.setAlpha(min(255, self._border_glow + 100))
        painter.setPen(QPen(border_color, 2))
        painter.drawRoundedRect(rect, 8, 8)

        # 内发光
        inner_glow = QColor(COLORS['accent_cyan'])
        inner_glow.setAlpha(self._border_glow // 4)
        painter.setPen(QPen(inner_glow, 1))
        painter.drawRoundedRect(rect.adjusted(1, 1, -1, -1), 7, 7)


class NeonButton(QLabel):

    def __init__(self, text, color=COLORS['accent_cyan'], parent=None):
        super().__init__(text, parent)
        self.color = color
        self._glow = 100
        self.setFixedHeight(50)
        self.setAlignment(Qt.AlignCenter)
        self.setFont(QFont("Arial", 14, QFont.Bold))

        # 霓虹闪烁动画
        self.glow_animation = QPropertyAnimation(self, b"glow")
        self.glow_animation.setDuration(2000)
        self.glow_animation.setEasingCurve(QEasingCurve.InOutSine)
        self.glow_animation.setStartValue(50)
        self.glow_animation.setEndValue(200)
        self.glow_animation.setLoopCount(-1)
        self.glow_animation.start()

    @pyqtProperty(int)
    def glow(self):
        return self._glow

    @glow.setter
    def glow(self, value):
        self._glow = value
        self.update()

    def paintEvent(self, event):
        painter = QPainter(self)
        painter.setRenderHint(QPainter.Antialiasing)

        rect = self.rect()

        # 背景渐变
        gradient = QLinearGradient(0, 0, 0, rect.height())
        bg_color = QColor(self.color)
        bg_color.setAlpha(30)
        gradient.setColorAt(0, bg_color)
        bg_color.setAlpha(10)
        gradient.setColorAt(1, bg_color)

        painter.setBrush(QBrush(gradient))
        painter.setPen(Qt.NoPen)
        painter.drawRoundedRect(rect, 25, 25)

        # 霓虹边框
        glow_color = QColor(self.color)
        glow_color.setAlpha(self._glow)
        painter.setPen(QPen(glow_color, 3))
        painter.drawRoundedRect(rect.adjusted(1, 1, -1, -1), 24, 24)

        # 文字
        painter.setPen(QColor(COLORS['text_primary']))
        painter.drawText(rect, Qt.AlignCenter, self.text())


class SciFiChart(FigureCanvas):

    def __init__(self, parent=None):
        self.fig = Figure(figsize=(6, 5), facecolor='#0a0a0a')
        super().__init__(self.fig)
        self.setParent(parent)

        self.fig.subplots_adjust(left=0.1, right=0.95, top=0.9, bottom=0.15)
        self.ax = self.fig.add_subplot(111)

        self.ax.set_facecolor('#0a0a0a')
        self.ax.grid(True, linestyle='--', alpha=0.3, color=COLORS['accent_cyan'])

        for spine in self.ax.spines.values():
            spine.set_color(COLORS['accent_cyan'])
            spine.set_linewidth(2)

        self.ax.tick_params(colors=COLORS['text_primary'], labelsize=10)
        self.ax.set_title('实时分拣数据监控', color=COLORS['accent_cyan'],
                          fontsize=16, fontweight='bold', pad=20)

    def update_chart(self, counts):
        self.ax.clear()
        self.ax.set_facecolor('#0a0a0a')

        if not counts:
            counts = {name: 0 for name in CLASSES}

        levels = list(counts.keys())
        values = list(counts.values())

        colors = [ENERGY_COLORS.get(level.lower(), '#00d4ff') for level in levels]

        if len(levels) > len(colors):
            colors = colors * (len(levels) // len(colors) + 1)

        # 创建渐变条形图
        bars = []
        for i, (level, value) in enumerate(zip(levels, values)):
            # 主条形
            bar = self.ax.bar(i, value, color=colors[i], alpha=0.8,
                              edgecolor=colors[i], linewidth=2)[0]
            bars.append(bar)

            # 发光效果
            #self.ax.bar(i, value, color=colors[i], alpha=0.3, width=1.2)

            # 数值标签
            if value > 0:
                self.ax.text(i, value + max(values) * 0.02, str(value),
                             ha='center', va='bottom', color=COLORS['text_primary'],
                             fontweight='bold', fontsize=12)

        # 网格和样式
        self.ax.grid(True, linestyle='--', alpha=0.3, color=COLORS['accent_cyan'])
        self.ax.set_ylim(0, max(values) * 1.2 if values else 1)

        # 设置x轴标签
        self.ax.set_xticks(range(len(levels)))
        self.ax.set_xticklabels(levels, color=COLORS['text_primary'], fontweight='bold')

        # 标题和标签
        self.ax.set_title('◢ 实时分拣数据监控 ◣', color=COLORS['accent_cyan'],
                          fontsize=14, fontweight='bold', pad=20)
        self.ax.set_ylabel('分拣数量', color=COLORS['text_primary'], fontweight='bold')

        # 边框样式
        for spine in self.ax.spines.values():
            spine.set_color(COLORS['accent_cyan'])
            spine.set_linewidth(2)

        self.ax.tick_params(colors=COLORS['text_primary'])
        self.draw()


class MainUI(QWidget):
    def __init__(self, rknn_lite):
        super().__init__()
        self.setWindowTitle("◢ AI智能能效识别系统 ◣")
        self.setGeometry(50, 50, 1600, 900)

        # 设置窗口样式
        self.setStyleSheet(f"""
            QWidget {{
                background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                    stop:0 {COLORS['bg_primary']}, 
                    stop:0.3 {COLORS['bg_secondary']}, 
                    stop:1 {COLORS['bg_tertiary']});
                color: {COLORS['text_primary']};
                font-family: "Microsoft YaHei", "Arial";
            }}
        """)

        self.rknn_lite = rknn_lite
        self.detect = Object_detect(self.rknn_lite)

        try:
            self.detect.run()
        except Exception:
            pass

        # 相机初始化
        self.cap = cv2.VideoCapture(0)
        if not self.cap.isOpened():
            self.cap.open()

        # 数据平滑
        self._acc_count = 0
        self._acc_x = 0.0
        self._acc_y = 0.0
        self._last_conf = 0.0
        self._last_level_name = CLASSES[0]

        self.init_ui()

        # 更新定时器
        self.timer = QTimer()
        self.timer.timeout.connect(self.update_ui)
        self.timer.start(50)  

    def closeEvent(self, event):
        if hasattr(self, 'cap') and self.cap.isOpened():
            self.cap.release()
        try:
            if hasattr(self.rknn_lite, 'release'):
                self.rknn_lite.release()
        except Exception:
            pass
        event.accept()

    def init_ui(self):
        main_layout = QVBoxLayout()
        main_layout.setContentsMargins(20, 15, 20, 20)
        main_layout.setSpacing(15)

        # 标题区域
        self.create_title_section(main_layout)

        # 主内容区域
        self.create_main_content(main_layout)

        # 状态栏
        self.create_status_section(main_layout)

        self.setLayout(main_layout)

    def create_title_section(self, parent_layout):
        """创建标题区域"""
        title_frame = HolographicFrame()
        title_frame.setFixedHeight(80)

        title_layout = QHBoxLayout(title_frame)
        title_layout.setContentsMargins(20, 10, 20, 10)

        # 主标题
        title = AnimatedLabel("◢ AI智能能效识别系统 ◣")
        title.setAlignment(Qt.AlignCenter)
        title.setFont(QFont("Arial", 28, QFont.Bold))
        title.setStyleSheet(f"""
            color: {COLORS['accent_cyan']};
            text-shadow: 0px 0px 20px {COLORS['glow_cyan']};
        """)
        title.start_glow()

        title_layout.addWidget(title)
        parent_layout.addWidget(title_frame)

    def create_main_content(self, parent_layout):
        """创建主内容区域"""
        content_layout = QHBoxLayout()
        content_layout.setSpacing(20)

        # 左侧：视频显示区域
        self.create_video_section(content_layout)

        # 右侧：数据分析区域
        self.create_analysis_section(content_layout)

        parent_layout.addLayout(content_layout)

    def create_video_section(self, parent_layout):
        """创建视频显示区域"""
        video_frame = HolographicFrame()
        video_layout = QVBoxLayout(video_frame)
        video_layout.setContentsMargins(15, 15, 15, 15)
        video_layout.setSpacing(10)

        # 视频标题
        video_title = QLabel("◢ 实时检测视野 ◣")
        video_title.setAlignment(Qt.AlignCenter)
        video_title.setFont(QFont("Arial", 16, QFont.Bold))
        video_title.setStyleSheet(f"""
            color: {COLORS['accent_blue']};
            margin-bottom: 10px;
            text-shadow: 0px 0px 10px {COLORS['glow_blue']};
        """)
        video_layout.addWidget(video_title)

        # 视频显示区域
        self.image_label = QLabel()
        self.image_label.setFixedSize(1000, 750)
        self.image_label.setStyleSheet(f"""
            background: {COLORS['bg_primary']};
            border: 2px solid {COLORS['accent_blue']};
            border-radius: 10px;
        """)
        self.image_label.setAlignment(Qt.AlignCenter)
        video_layout.addWidget(self.image_label, alignment=Qt.AlignCenter)

        parent_layout.addWidget(video_frame, stretch=3)

    def create_analysis_section(self, parent_layout):
        """创建数据分析区域"""
        analysis_layout = QVBoxLayout()
        analysis_layout.setSpacing(25)

        # 实时数据面板
        self.create_data_panel(analysis_layout)

        # 图表区域
        self.create_chart_section(analysis_layout)

        parent_layout.addLayout(analysis_layout, stretch=2)

    def create_data_panel(self, parent_layout):
        """创建数据面板"""
        data_frame = HolographicFrame()
        data_frame.setFixedHeight(200)

        data_layout = QVBoxLayout(data_frame)
        data_layout.setContentsMargins(20, 15, 20, 15)
        data_layout.setSpacing(10)

        # 数据标题
        data_title = QLabel("◢ 实时检测数据 ◣")
        data_title.setAlignment(Qt.AlignCenter)
        data_title.setFont(QFont("Arial", 14, QFont.Bold))
        data_title.setStyleSheet(f"""
            color: {COLORS['accent_green']};
            text-shadow: 0px 0px 10px {COLORS['accent_green']};
        """)
        data_layout.addWidget(data_title)

        # 检测等级显示
        self.level_label = NeonButton("等级: 待检测", COLORS['accent_cyan'])
        self.level_label.setFont(QFont("Arial", 16, QFont.Bold))
        data_layout.addWidget(self.level_label)
        data_layout.addSpacing(10)
        # 置信度显示
        self.conf_label = NeonButton("置信度: 0.00", COLORS['accent_orange'])
        self.conf_label.setFont(QFont("Arial", 16, QFont.Bold))
        data_layout.addWidget(self.conf_label)

        parent_layout.addWidget(data_frame)

    def create_chart_section(self, parent_layout):
        """创建图表区域"""
        chart_frame = HolographicFrame()
        chart_layout = QVBoxLayout(chart_frame)
        chart_layout.setContentsMargins(10, 10, 10, 10)

        # 图表
        self.chart = SciFiChart()
        chart_layout.addWidget(self.chart)

        parent_layout.addWidget(chart_frame)

    def create_status_section(self, parent_layout):
        """创建状态栏"""
        status_frame = HolographicFrame()
        status_frame.setFixedHeight(60)

        status_layout = QHBoxLayout(status_frame)
        status_layout.setContentsMargins(20, 10, 20, 10)

        # 系统状态
        status_left = QLabel("◢ 系统状态: 运行中")
        status_left.setFont(QFont("Arial", 12, QFont.Bold))
        status_left.setStyleSheet(f"color: {COLORS['success']};")

        # 时间显示
        self.time_label = QLabel()
        self.time_label.setFont(QFont("Arial", 12, QFont.Bold))
        self.time_label.setStyleSheet(f"color: {COLORS['accent_cyan']};")
        self.time_label.setAlignment(Qt.AlignRight)

        status_layout.addWidget(status_left)
        status_layout.addStretch()
        status_layout.addWidget(self.time_label)

        parent_layout.addWidget(status_frame)

    def update_ui(self):
        """更新UI界面"""
        # 更新时间
        current_time = time.strftime("%Y-%m-%d %H:%M:%S")
        self.time_label.setText(f"当前时间: {current_time}")

        max_frames = 11
        bo=1
        for _ in range(max_frames):
            ret, frame = self.cap.read()
            if not ret or frame is None:
                continue

            frame_proc = self.detect.transform_frame(frame) if hasattr(self.detect, 'transform_frame') else frame
            result = self.detect.get_infer_data(frame_proc) if hasattr(self.detect, 'get_infer_data') else None

            if result:
                try:
                    x1, y1, x2, y2 = map(int, result[:4])
                    x = int((x1 + x2) / 2)
                    y = int((y1 + y2) / 2)
                    class_id = int(result[4])
                    conf = float(result[5]) if len(result) > 5 else 0.0
                except Exception:
                    continue

                if hasattr(self.detect, 'get_position'):
                    real_x, real_y = self.detect.get_position(x, y)
                else:
                    real_x, real_y = x, y

                self._acc_count += 1
                self._acc_x += real_x
                self._acc_y += real_y
                self._last_conf = conf
                self._last_level_name = CLASSES[class_id] if class_id < len(CLASSES) else str(class_id)

                if hasattr(self.detect, 'get_infer_img'):
                    img_det = self.detect.get_infer_img(frame_proc)
                else:
                    img_det = frame

                # 显示图像
                rgb = cv2.cvtColor(img_det, cv2.COLOR_BGR2RGB)
                h, w, ch = rgb.shape
                bytes_per_line = ch * w
                qimg = QImage(rgb.data, w, h, bytes_per_line, QImage.Format_RGB888)
                pix = QPixmap.fromImage(qimg)
                scaled = pix.scaled(self.image_label.size(), Qt.KeepAspectRatio, Qt.SmoothTransformation)
                self.image_label.setPixmap(scaled)
                break
            else:
                # 显示原始图像
                rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
                h, w, ch = rgb.shape
                bytes_per_line = ch * w
                qimg = QImage(rgb.data, w, h, bytes_per_line, QImage.Format_RGB888)
                pix = QPixmap.fromImage(qimg)
                scaled = pix.scaled(self.image_label.size(), Qt.KeepAspectRatio, Qt.SmoothTransformation)
                self.image_label.setPixmap(scaled)
                break

        # 数据处理和显示更新
        if self._acc_count >= 5:  # 降低阈值以获得更快响应
            avg_x = self._acc_x / self._acc_count
            avg_y = self._acc_y / self._acc_count

            try:
                if hasattr(self.detect, 'decide_move'):
                    self.detect.decide_move(avg_x, avg_y, self._last_level_name)
            except Exception:
                pass

            # 更新数据显示
            self.level_label.setText(f"等级: {self._last_level_name}")
            self.conf_label.setText(f"置信度: {self._last_conf:.3f}")

            # 重置累加器
            self._acc_count = 0
            self._acc_x = 0.0
            self._acc_y = 0.0

            # 更新图表
            counts = getattr(self.detect, 'counts', None)
            self.chart.update_chart(counts)
        else:
            # 显示当前数据
            self.level_label.setText(f"等级: {self._last_level_name}")
            self.conf_label.setText(f"置信度: {self._last_conf:.3f}")


if __name__ == '__main__':
    # 初始化RKNN
    rknn_lite = RKNNLite()
    print('--> Loading RKNN model')
    ret = rknn_lite.load_rknn(RKNN_MODEL)
    if ret != 0:
        print('Load RKNN model failed')
        exit(ret)
    print('Model loaded successfully')

    print('--> Initializing runtime environment')
    ret = rknn_lite.init_runtime()
    if ret != 0:
        print('Init runtime environment failed!')
        exit(ret)
    print('Runtime initialized successfully')

    app = QApplication(sys.argv)
    ui = MainUI(rknn_lite)
    ui.show()
    sys.exit(app.exec_())
