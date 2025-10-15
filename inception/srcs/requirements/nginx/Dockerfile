FROM debian:bullseye

RUN apt-get update
RUN apt-get install -y \ 
nginx \
curl \
openssl
COPY ./tools/default /etc/nginx/sites-available/.
HEALTHCHECK --interval=30s --timeout=60s --start-period=5s --retries=3 CMD curl -f -k https://localhost/ > /dev/null
RUN mkdir /etc/nginx/ssl
RUN chmod 700 /etc/nginx/ssl
RUN openssl req -x509 -nodes -days 365 -newkey rsa:2048 -keyout /etc/nginx/ssl/gylim.key -out /etc/nginx/ssl/gylim.pem -subj "/C=KR/ST=Seoul/L=Seoul/O=42Seoul/CN=localhost/" 
EXPOSE 443
CMD [ "nginx", "-g", "daemon off;" ]
