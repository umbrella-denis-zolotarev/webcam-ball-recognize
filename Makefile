.PHONY: build clean node-up node-down node-logs

# cmake
cmake-compile:
	cmake -B cmake_compile -S cmake && cmake --build cmake_compile
cmake-compile-clean:
	rm -rf cmake_compile
cmake-up:
	cmake_compile/CameraCapture

# node
node-status:
	docker compose -f node/docker-compose.yml ps
node-up:
	docker compose -f node/docker-compose.yml up -d
	$(MAKE) node-status
node-stop:
	docker compose -f node/docker-compose.yml stop
	$(MAKE) node-status
node-restart: node-stop node-up
node-logs:
	docker compose -f node/docker-compose.yml logs -f

# all
restart: cmake-compile-clean cmake-compile node-restart cmake-up
restart-c: cmake-compile-clean cmake-compile cmake-up
