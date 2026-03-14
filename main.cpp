#include <iostream>
#include <filesystem>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <opencv2/opencv.hpp>

int main() {
    cv::VideoCapture cap(0);

    if (!cap.isOpened()) {
        std::cerr << "Error: could not open camera" << std::endl;
        return 1;
    }

    cv::Mat frame;
    cap >> frame;

    if (frame.empty()) {
        std::cerr << "Error: captured empty frame" << std::endl;
        return 1;
    }

    std::filesystem::create_directories("screenshots");

    std::time_t now = std::time(nullptr);
    std::ostringstream oss;
    oss << "screenshots/" << std::put_time(std::localtime(&now), "%Y-%m-%d_%H-%M-%S") << ".png";

    const std::string output = oss.str();
    cv::imwrite(output, frame);
    std::cout << "Screenshot saved to " << output << std::endl;

    return 0;
}
