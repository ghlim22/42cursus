NAME = inception
COMPOSE_PATH = ./srcs/docker-compose.yml
DOCKER = docker
DOCKER_COMPOSE = docker compose -f $(COMPOSE_PATH)
VOLUME_PATH=/home/gylim/data
DB_DATA_PATH=$(VOLUME_PATH)/db_data
WEB_DATA_PATH=$(VOLUME_PATH)/web_data
DB_VOLUME=inception-db_data
WEB_VOLUME=inception-web_data

all: up

up:
	@mkdir -p $(DB_DATA_PATH) $(WEB_DATA_PATH)
	@$(DOCKER_COMPOSE) up -d --build

start:
	@$(DOCKER_COMPOSE) start

stop:
	@$(DOCKER_COMPOSE) stop

down:
	@$(DOCKER_COMPOSE) down

clean: down
	@docker system prune -f
	@docker volume rm $$(docker volume ls -q)
	@sudo rm -rf $(DB_DATA_PATH) $(WEB_DATA_PATH)
  