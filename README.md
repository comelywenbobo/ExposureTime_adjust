# ExposureTime_adjust

一个基于OpenCV的图像曝光时间调整工具，用于计算和调整图像的曝光参数。

## 功能说明

该工具提供两种工作模式：

### 软件模式（默认）
- 计算图像的平均亮度
- 根据目标亮度计算所需的曝光补偿值（EV）
- 计算新的曝光时间参数

### 硬件模拟模式
- 计算图像的平均亮度
- 根据目标亮度计算所需的曝光补偿值（EV）
- 实际调整图像亮度，模拟曝光时间调整
- 显示原始图像和调整后的图像
- 保存调整后的图像

## 技术栈

- C++17
- OpenCV 库
- CMake 构建系统

## 项目结构

```
ExposureTime_adjust/
├── main.cpp          # 主程序文件
├── CMakeLists.txt    # CMake 构建配置
├── .vscode/         # VS Code 配置
└── out/             # 构建输出目录
    └── build/       # CMake 构建文件
```

## 安装依赖

### Windows 平台

1. 安装 Visual Studio Community 2022
2. 安装 CMake 3.10 或更高版本
3. 安装 OpenCV 库：
   - 可以通过 vcpkg 安装：`vcpkg install opencv[core,imgproc,highgui]`
   - 或直接下载 OpenCV 预编译版本并配置环境变量

### Linux 平台

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake libopencv-dev
```

## 构建项目

### 使用 CMake

```bash
# 创建构建目录
mkdir -p build
cd build

# 配置 CMake
cmake ..

# 构建项目
cmake --build . --config Debug
```

### 使用 VS Code

1. 打开项目目录
2. 确保已安装 CMake Tools 扩展
3. 点击状态栏的构建按钮或使用快捷键 Ctrl+Shift+B

## 使用说明

### 准备工作

1. 将需要处理的两张图像文件命名为 `image1.jpg` 和 `image2.jpg`
2. 将这两张图像放置在可执行文件所在的目录中

### 运行程序

```bash
# 在构建输出目录中运行
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:/path/to/opencv/lib  # Linux 平台设置库路径
./ExposureTime_adjust
```

### 输出结果

#### 软件模式
```
Target Brightness: 128.5  # 第一张图像的平均亮度
Current Brightness: 85.3  # 第二张图像的平均亮度
Exposure Compensation (EV): 0.58  # 需要的曝光补偿值
New Exposure Time (seconds): 0.0148  # 新的曝光时间
```

#### 硬件模拟模式
```
Target Brightness: 128.5  # 第一张图像的平均亮度
Current Brightness: 85.3  # 第二张图像的平均亮度
Exposure Compensation (EV): 0.58  # 需要的曝光补偿值
Adjusted image saved as 'adjusted_image2.jpg'  # 保存调整后的图像
```

## 模式切换

要切换工作模式，修改 `main.cpp` 文件中的宏定义：

```cpp
#define SOFTWARE  // 默认软件模式
// #undef SOFTWARE  // 取消注释以切换到硬件模拟模式
```

## 核心算法

### 曝光补偿计算
```cpp
double calculateExposureCompensation(double targetBrightness, double currentBrightness) {
    return log2(targetBrightness / currentBrightness);
}
```

### 新曝光时间计算
```cpp
double calculateNewExposureTime(double originalExposureTime, double exposureCompensation) {
    return originalExposureTime * pow(2, exposureCompensation);
}
```

### 图像亮度调整
```cpp
void adjustImageExposure(cv::Mat& image, double exposureCompensation) {
    double factor = pow(2, exposureCompensation);
    image.convertTo(image, -1, factor, 0);
}
```

## 注意事项

1. 确保输入图像格式为 JPG
2. 程序默认假设原始曝光时间为 1/100 秒，可以根据实际情况修改
3. 调整图像亮度可能导致像素值溢出，程序会自动裁剪到有效范围
4. 在硬件模拟模式下，程序会创建两个显示窗口，需要手动关闭

## 许可证

MIT License

## 作者

[您的姓名或组织]}}}