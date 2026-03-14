.PHONY: build clean node-up node-down node-logs

build:
	cmake -B build -S . && cmake --build build

clean:
	rm -rf build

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
