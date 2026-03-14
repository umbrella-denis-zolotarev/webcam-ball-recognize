const net = require("net");
const http = require("http");
const fs = require("fs");
const path = require("path");

const TCP_PORT = 3030;
const HTTP_PORT = 8080;

let latestFrame = null;
const mjpegClients = new Set();

// HTTP server — serves HTML and MJPEG stream
const httpServer = http.createServer((req, res) => {
  if (req.url === "/") {
    const html = fs.readFileSync(path.join(__dirname, "index.html"));
    res.writeHead(200, { "Content-Type": "text/html" });
    res.end(html);
    return;
  }

  if (req.url === "/stream") {
    res.writeHead(200, {
      "Content-Type": "multipart/x-mixed-replace; boundary=frame",
      "Cache-Control": "no-cache",
      Connection: "keep-alive",
    });

    mjpegClients.add(res);
    if (latestFrame) pushFrame(res, latestFrame);

    req.on("close", () => mjpegClients.delete(res));
    return;
  }

  res.writeHead(404);
  res.end();
});

function pushFrame(res, frame) {
  res.write(
    `--frame\r\nContent-Type: image/jpeg\r\nContent-Length: ${frame.length}\r\n\r\n`
  );
  res.write(frame);
  res.write("\r\n");
}

httpServer.listen(HTTP_PORT, "0.0.0.0", () => {
  console.log(`HTTP server listening on http://0.0.0.0:${HTTP_PORT}`);
});

// TCP server — receives frames from C++
const tcpServer = net.createServer((socket) => {
  console.log("C++ client connected");

  let buffer = Buffer.alloc(0);

  socket.on("data", (data) => {
    buffer = Buffer.concat([buffer, data]);

    while (buffer.length >= 4) {
      const frameSize = buffer.readUInt32BE(0);
      if (buffer.length < 4 + frameSize) break;

      const frame = buffer.slice(4, 4 + frameSize);
      buffer = buffer.slice(4 + frameSize);

      latestFrame = frame;
      for (const client of mjpegClients) pushFrame(client, frame);
    }
  });

  socket.on("end", () => console.log("C++ client disconnected"));
  socket.on("error", (err) => console.error("Socket error:", err.message));
});

tcpServer.listen(TCP_PORT, "0.0.0.0", () => {
  console.log(`TCP server listening on port ${TCP_PORT}`);
});
