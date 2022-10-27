FROM python:3
WORKDIR /app
COPY . .
RUN python3 -c "$(curl -fsSL https://raw.githubusercontent.com/platformio/platformio/master/scripts/get-platformio.py)"
EXPOSE 8888
CMD [ "sh", "./run_native.sh" ]
