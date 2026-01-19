#include <iostream>
#include <cmath>
#include <opencv2/opencv.hpp>

#define SOFTWARE

#ifndef SOFTWARE
// 函数：计算曝光补偿
double calculateExposureCompensation(double targetBrightness, double currentBrightness) {
    return log2(targetBrightness / currentBrightness);
}

// 函数：调整图像亮度（模拟曝光时间调整）
void adjustImageExposure(cv::Mat& image, double exposureCompensation) {
    // 计算亮度调整系数
    double factor = pow(2, exposureCompensation);

    // 调整图像亮度
    image.convertTo(image, -1, factor, 0);
}

// 函数：计算图像的平均亮度
double calculateAverageBrightness(const cv::Mat& image) {
    if (image.empty()) {
        std::cerr << "Error: Image is empty!" << std::endl;
        return -1;
    }

    // 将图像转换为灰度图
    cv::Mat grayImage;
    cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);

    // 计算灰度图的平均亮度
    cv::Scalar meanBrightness = cv::mean(grayImage);
    return meanBrightness[0]; // 返回亮度值
}

// 函数：调整显示窗口
void showImageInWindow(const std::string& windowName, const cv::Mat& image, int width, int height, int x, int y) {
    cv::namedWindow(windowName, cv::WINDOW_NORMAL); // 创建可调整大小的窗口
    cv::resizeWindow(windowName, width, height);    // 设置窗口大小
    cv::moveWindow(windowName, x, y);               // 设置窗口位置
    cv::imshow(windowName, image);                 // 显示图像
}

int main() {
    // 读取两张JPG图像
    cv::Mat image1 = cv::imread("image1.jpg");
    cv::Mat image2 = cv::imread("image2.jpg");

    if (image1.empty() || image2.empty()) {
        std::cerr << "Error: Could not load images!" << std::endl;
        return -1;
    }

    // 计算两张图像的平均亮度
    double targetBrightness = calculateAverageBrightness(image1); // 第一张照片的亮度
    double currentBrightness = calculateAverageBrightness(image2); // 第二张照片的亮度

    std::cout << "Target Brightness: " << targetBrightness << std::endl;
    std::cout << "Current Brightness: " << currentBrightness << std::endl;

    // 计算曝光补偿
    double exposureCompensation = calculateExposureCompensation(targetBrightness, currentBrightness);
    std::cout << "Exposure Compensation (EV): " << exposureCompensation << std::endl;

    // 调整第二张照片的亮度（模拟曝光时间调整）
    cv::Mat adjustedImage = image2.clone(); // 克隆图像以避免修改原始图像
    adjustImageExposure(adjustedImage, exposureCompensation);

    // 保存调整后的图像
    cv::imwrite("adjusted_image2.jpg", adjustedImage);
    std::cout << "Adjusted image saved as 'adjusted_image2.jpg'" << std::endl;

    // 显示原始图像和调整后的图像
    int windowWidth = 800;  // 窗口宽度
    int windowHeight = 600; // 窗口高度

    // 显示原始图像（image2）
    showImageInWindow("Original Image", image2, windowWidth, windowHeight, 50, 50);

    // 显示调整后的图像
    showImageInWindow("Adjusted Image", adjustedImage, windowWidth, windowHeight, 900, 50);

    // 等待用户按键
    cv::waitKey(0);

    // 关闭所有窗口
    cv::destroyAllWindows();

    return 0;
}

#else
// 函数：计算曝光补偿
double calculateExposureCompensation(double targetBrightness, double currentBrightness) {
    return log2(targetBrightness / currentBrightness);
}

// 函数：计算新的曝光时间
double calculateNewExposureTime(double originalExposureTime, double exposureCompensation) {
    return originalExposureTime * pow(2, exposureCompensation);
}

// 函数：计算图像的平均亮度
double calculateAverageBrightness(const cv::Mat& image) {
    if (image.empty()) {
        std::cerr << "Error: Image is empty!" << std::endl;
        return -1;
    }

    // 将图像转换为灰度图
    cv::Mat grayImage;
    cv::cvtColor(image, grayImage, cv::COLOR_BGR2GRAY);

    // 计算灰度图的平均亮度
    cv::Scalar meanBrightness = cv::mean(grayImage);
    return meanBrightness[0]; // 返回亮度值
}

int main() {
    // 读取两张JPG图像
    cv::Mat image1 = cv::imread("image1.jpg");
    cv::Mat image2 = cv::imread("image2.jpg");

    if (image1.empty() || image2.empty()) {
        std::cerr << "Error: Could not load images!" << std::endl;
        return -1;
    }

    // 计算两张图像的平均亮度
    double targetBrightness = calculateAverageBrightness(image1); // 第一张照片的亮度
    double currentBrightness = calculateAverageBrightness(image2); // 第二张照片的亮度

    std::cout << "Target Brightness: " << targetBrightness << std::endl;
    std::cout << "Current Brightness: " << currentBrightness << std::endl;

    // 原始曝光时间（假设为1/100秒）
    double originalExposureTime = 1.0 / 100.0;

    // 计算曝光补偿
    double exposureCompensation = calculateExposureCompensation(targetBrightness, currentBrightness);
    std::cout << "Exposure Compensation (EV): " << exposureCompensation << std::endl;

    // 计算新的曝光时间
    double newExposureTime = calculateNewExposureTime(originalExposureTime, exposureCompensation);
    std::cout << "New Exposure Time (seconds): " << newExposureTime << std::endl;

    return 0;
}
#endif