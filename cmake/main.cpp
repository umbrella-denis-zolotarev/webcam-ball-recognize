#include <iostream>
#include <vector>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <opencv2/opencv.hpp>

static const int WEBCAM_DEVICE_ID = 0; // 0 - last connected
static const int PORT = 3030;
static const char* HOST = "127.0.0.1";

cv::VideoCapture openWebCamera(int deviceId) {
    cv::VideoCapture webCamStream(deviceId);
    if (!webCamStream.isOpened()) {
        std::cerr << "Error: could not open camera " << deviceId << std::endl;
    }
    return webCamStream;
}

int connectToImageReceiverSocket(const char* host, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Error: could not create socket" << std::endl;
        return -1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, host, &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Error: could not connect to " << host << ":" << port << std::endl;
        close(sock);
        return -1;
    }

    std::cout << "Connected to " << host << ":" << port << std::endl;
    return sock;
}

bool sendFrameToImageReceiver(int sock, const cv::Mat& frame) {
    std::vector<uchar> buf;
    std::vector<int> params = {cv::IMWRITE_JPEG_QUALITY, 80};
    cv::imencode(".jpg", frame, buf, params);

    uint32_t size = htonl(static_cast<uint32_t>(buf.size()));
    if (send(sock, &size, sizeof(size), 0) < 0) return false;
    if (send(sock, buf.data(), buf.size(), 0) < 0) return false;
    return true;
}

int main() {
    cv::VideoCapture webCamStream = openWebCamera(WEBCAM_DEVICE_ID);
    if (!webCamStream.isOpened()) return 1;

    int sock = connectToImageReceiverSocket(HOST, PORT);
    if (sock < 0) return 1;

    cv::Mat frame, gray, blurred;

    while (true) {
        webCamStream >> frame;
        if (frame.empty()) break;

        // Convert to grayscale and blur for circle detection
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, blurred, cv::Size(9, 9), 2);

        // Detect circles (balls) using Hough transform
        std::vector<cv::Vec3f> circles;
        cv::HoughCircles(blurred, circles, cv::HOUGH_GRADIENT, 1.2,
                         blurred.rows / 8,  // min distance between centers
                         100,               // Canny high threshold
                         30,                // accumulator threshold
                         10,                // min radius
                         200);              // max radius

        // Draw detected balls
        for (const auto& c : circles) {
            cv::Point center(cvRound(c[0]), cvRound(c[1]));
            int radius = cvRound(c[2]);
            cv::circle(frame, center, radius, cv::Scalar(0, 255, 0), 2);
            cv::circle(frame, center, 3, cv::Scalar(0, 0, 255), -1);
            cv::putText(frame, "Ball", cv::Point(center.x - 20, center.y - radius - 10),
                        cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 0), 2);
        }

        //if (!circles.empty()) {
        //    std::cout << "Detected " << circles.size() << " ball(s)" << std::endl;
        //}

        if (!sendFrameToImageReceiver(sock, frame)) break;
    }

    close(sock);
    return 0;
}
