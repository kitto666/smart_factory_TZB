import sys
import time
import numpy as np
from PyQt5.QtWidgets import QApplication, QLabel, QWidget, QVBoxLayout, QHBoxLayout, QFrame
from PyQt5.QtGui import QPixmap, QImage, QFont, QPainter, QPen, QBrush, QColor, QLinearGradient
from PyQt5.QtCore import Qt, QTimer, QPropertyAnimation, QEasingCurve, pyqtProperty
from matplotlib.backends.backend_qt5agg import FigureCanvasQTAgg as FigureCanvas
from matplotlib.figure import Figure
import cv2
import matplotlib

# 禁用matplotlib的交互模式
matplotlib.use('Agg')

# 科幻色彩方案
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

# 模拟的能效等级
CLASSES = ['1级', '2级', '3级']


class AnimatedLabel(QLabel):
    """带动画效果的标签"""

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

    def paintEvent(self, event):
        painter = QPainter(self)
        painter.setRenderHint(QPainter.Antialiasing)

        # 发光文字效果
        glow_color = QColor(COLORS['accent_cyan'])
        glow_color.setAlpha(self._glow_radius * 10)
        painter.setPen(QPen(glow_color, 2))
        painter.drawText(self.rect(), Qt.AlignCenter, self.text())

        # 主文字
        painter.setPen(QPen(QColor(COLORS['text_primary']), 1))
        painter.drawText(self.rect(), Qt.AlignCenter, self.text())

    def start_glow(self):
        self.animation.start()


class HolographicFrame(QFrame):
    """全息投影风格的框架"""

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


class SciFiChart(FigureCanvas):
    """科幻风格图表"""

    def __init__(self, parent=None):
        self.fig = Figure(figsize=(6, 5), facecolor='#0a0a0a')
        super().__init__(self.fig)
        self.setParent(parent)
        self.fig.subplots_adjust(left=0.1, right=0.95, top=0.9, bottom=0.15)
        self.ax = self.fig.add_subplot(111)

        # 设置科幻风格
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

        # 能效等级标准颜色（1级绿色，2级黄色，3级红色）
        colors = [COLORS['accent_green'], COLORS['accent_orange'], COLORS['warning']]

        bars = self.ax.bar(levels, values, color=colors, alpha=0.8, edgecolor='white', linewidth=2)

        # 数值标签
        for bar, val in zip(bars, values):
            self.ax.text(bar.get_x() + bar.get_width() / 2, val + 0.5, str(val),
                         ha='center', va='bottom', color='white', fontweight='bold')

        # 重新设置样式
        self.ax.grid(True, linestyle='--', alpha=0.3, color=COLORS['accent_cyan'])
        self.ax.set_ylim(0, max(values) * 1.2 if values else 10)
        self.ax.tick_params(colors=COLORS['text_primary'])
        self.draw()


class MainUI(QWidget):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("AI智能能效识别系统")
        self.setGeometry(50, 50, 1600, 900)
        self.setStyleSheet(f"background: {COLORS['bg_primary']}; color: {COLORS['text_primary']};")

        # 模拟数据
        self._last_level_name = "1级"
        self._last_conf = 0.95
        self.test_img = np.zeros((600, 800, 3), dtype=np.uint8)
        self.test_img[:] = (50, 50, 150)  # 深蓝色背景

        self.init_ui()
        self.timer = QTimer()
        self.timer.timeout.connect(self.update_ui)
        self.timer.start(1000)  # 1秒更新一次

    def init_ui(self):
        main_layout = QVBoxLayout()
        main_layout.setContentsMargins(20, 15, 20, 20)
        main_layout.setSpacing(15)

        # 标题
        title = AnimatedLabel("◢ AI NEURAL ENERGY DETECTION SYSTEM ◣")
        title.setAlignment(Qt.AlignCenter)
        title.setFont(QFont("Arial", 28, QFont.Bold))
        title.setStyleSheet(f"color: {COLORS['accent_cyan']};")
        title.start_glow()
        main_layout.addWidget(title)

        # 主内容区
        content_layout = QHBoxLayout()

        # 左侧视频区域
        video_frame = HolographicFrame()
        video_layout = QVBoxLayout(video_frame)
        self.image_label = QLabel()
        self.image_label.setFixedSize(800, 600)
        self.image_label.setStyleSheet(
            f"background: {COLORS['bg_secondary']}; border: 2px solid {COLORS['accent_blue']};")
        video_layout.addWidget(self.image_label)
        content_layout.addWidget(video_frame)

        # 右侧数据区域
        data_frame = HolographicFrame()
        data_layout = QVBoxLayout(data_frame)

        # 数据标签
        self.level_label = QLabel("等级: 1级")
        self.level_label.setFont(QFont("Arial", 24, QFont.Bold))
        self.level_label.setStyleSheet(f"color: {COLORS['accent_green']};")

        self.conf_label = QLabel("置信度: 0.95")
        self.conf_label.setFont(QFont("Arial", 24, QFont.Bold))
        self.conf_label.setStyleSheet(f"color: {COLORS['accent_orange']};")

        data_layout.addWidget(self.level_label)
        data_layout.addWidget(self.conf_label)

        # 图表
        self.chart = SciFiChart()
        data_layout.addWidget(self.chart)

        content_layout.addWidget(data_frame)
        main_layout.addLayout(content_layout)

        # 状态栏
        self.time_label = QLabel()
        self.time_label.setAlignment(Qt.AlignRight)
        main_layout.addWidget(self.time_label)

        self.setLayout(main_layout)
        self.update_image()  # 初始图像

    def update_image(self):
        """更新模拟图像"""
        rgb = cv2.cvtColor(self.test_img, cv2.COLOR_BGR2RGB)
        h, w, ch = rgb.shape
        qimg = QImage(rgb.data, w, h, ch * w, QImage.Format_RGB888)
        self.image_label.setPixmap(QPixmap.fromImage(qimg))

    def update_ui(self):
        """更新UI数据"""
        # 模拟时间
        current_time = time.strftime("%Y-%m-%d %H:%M:%S")
        self.time_label.setText(f"当前时间: {current_time}")

        # 模拟随机数据
        self._last_level_name = np.random.choice(["1级", "2级", "3级"])
        self._last_conf = round(np.random.uniform(0.7, 0.95), 3)
        self.level_label.setText(f"等级: {self._last_level_name}")
        self.conf_label.setText(f"置信度: {self._last_conf}")

        # 模拟图表数据
        counts = {
            "1级": np.random.randint(5, 15),
            "2级": np.random.randint(3, 10),
            "3级": np.random.randint(1, 5)
        }
        self.chart.update_chart(counts)


if __name__ == '__main__':
    app = QApplication(sys.argv)
    ui = MainUI()
    ui.show()
    sys.exit(app.exec_())