FROM debian:bullseye

RUN apt-get update
RUN apt-get install -y \ 
mariadb-server \
mariadb-client
COPY ./tools/50-server.cnf /etc/mysql/mariadb.conf.d/.
COPY --chmod=755 ./tools/docker-entrypoint.sh /tmp/.
HEALTHCHECK --interval=10s --timeout=30s --start-period=10s --retries=5 CMD mysqladmin ping -h localhost -u root --password=${MYSQL_ROOT_PASSWORD} > /dev/null
CMD ["/tmp/docker-entrypoint.sh"]
