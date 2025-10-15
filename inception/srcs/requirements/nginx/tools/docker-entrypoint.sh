#!/bin/bash

openssl genrsa -out /etc/ssl/private/sp.pem 2048
openssl req -x509 -new -days 365 -key /etc/ssl/private/sp.pem \
-out /etc/ssl/certs/c.crt \
-subj "/C=KR/ST=Seoul/L=None/O=None/CN=None"

exec nginx -g "daemon off;"
