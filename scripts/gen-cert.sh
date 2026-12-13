#!/bin/bash
set -e
HOST=${1:?"вкажіть IP або ім'я сервера, наприклад 26.37.177.75"}
OUT=${2:-.}
mkdir -p "$OUT"
if [[ "$HOST" =~ ^[0-9.]+$ ]]; then SAN="IP:$HOST,IP:127.0.0.1,IP:10.0.2.2,DNS:localhost"; else SAN="DNS:$HOST,IP:127.0.0.1,IP:10.0.2.2,DNS:localhost"; fi
openssl req -x509 -newkey rsa:2048 -nodes -sha256 -days 825 \
  -keyout "$OUT/server.key" -out "$OUT/server.crt" \
  -subj "/CN=$HOST" -addext "subjectAltName=$SAN"
echo "Створено $OUT/server.crt та $OUT/server.key (SAN: $SAN)"
