FROM debian:bullseye
RUN apt-get update
RUN apt-get install -y \
    php-fpm=2:7.4+76 \
    php-mysqli \
    curl
RUN mkdir -p /run/php
COPY ./tools/www.conf /etc/php/7.4/fpm/pool.d/.
COPY --chmod=755 ./tools/docker-entrypoint.sh /tmp/.
HEALTHCHECK --interval=30s --timeout=30s --start-period=5s --retries=3 CMD pidof php-fpm7.4 > /dev/null
CMD [ "/tmp/docker-entrypoint.sh" ]
