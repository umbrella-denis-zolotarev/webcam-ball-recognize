#include <iostream>
#include <vector>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <opencv2/opencv.hpp>

static const int PORT = 3030;
static const char* HOST = "127.0.0.1";

int main() {
    cv::VideoCapture cap(0);

    if (!cap.isOpened()) {
        std::cerr << "Error: could not open camera" << std::endl;
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        std::cerr << "Error: could not create socket" << std::endl;
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "Error: could not connect to " << HOST << ":" << PORT << std::endl;
        close(sock);
        return 1;
    }

    std::cout << "Connected to " << HOST << ":" << PORT << std::endl;

    cv::Mat frame;
    std::vector<uchar> buf;
    std::vector<int> params = {cv::IMWRITE_JPEG_QUALITY, 80};

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        cv::imencode(".jpg", frame, buf, params);

        uint32_t size = htonl(static_cast<uint32_t>(buf.size()));
        if (send(sock, &size, sizeof(size), 0) < 0) break;
        if (send(sock, buf.data(), buf.size(), 0) < 0) break;
    }

    close(sock);
    return 0;
}
