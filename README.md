# 树莓派智能小车

大一下学期高级程序设计语言课程作业 Lab 2。项目使用 C 和 Python，包含电机控制、手动操控、传感器循迹、摄像头和灯带实验。

| 文件 | 内容 |
| --- | --- |
| src/human.c | 键盘手动控制 |
| src/go.c、src/trace.c | 行驶与传感器控制 |
| src/dis.c | 距离检测与电机控制 |
| src/move.c | 移动实验，原始提交缺少引用的 include.h |
| src/photo.py、src/pic.py、src/red.py | 摄像头拍摄与颜色检测 |
| src/light.py | WS281x 灯带演示 |

在安装 WiringPi 并启用项目所用硬件接口的树莓派上，可以从仓库根目录编译四个独立程序。

    for program in go trace human dis; do
        gcc "src/$program.c" -o "$program" -lwiringPi
    done

运行摄像头脚本需要 Python 3、OpenCV 和 NumPy。灯带脚本需要 rpi_ws281x。GPIO 编号和设备索引以源码为准。

## 项目文档

[硬件接线与操作说明](docs/hardware-and-controls.md)
