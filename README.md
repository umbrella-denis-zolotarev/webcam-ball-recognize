For macos (manual description):
1) install cmake to compile c-program `brew install cmake`
2) install opencv lib to work with webcam in c-program `brew install opencv`
3) build с-program `make build`
4) start nodejs to capture webcam image from stream `make node-up`
5) run с-program to send webcam stream `build/./CameraCapture`

How it works (from AI):
- C++ streams frames over TCP to port 3030
- Node.js serves MJPEG stream at GET /stream — browsers natively display it in an <img> tag (no packages needed)
- HTML is served at http://localhost:8080  