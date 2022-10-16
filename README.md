# Hello Ulfius Webserver

This project acts as a playground to find out more about the
* [Ulfius Webserver](https://github.com/babelouest/ulfius/blob/master/example_programs/simple_example/simple_example.c)
as an option for the native presence-cube.

## Run

```sh
./run_native.sh

curl localhost:8888/status | jq
#  % Total    % Received % Xferd  Average Speed   Time    Time     Time  Current
#                                 Dload  Upload   Total   Spent    Left  Speed
#100   210  100   210    0     0   205k      0 --:--:-- --:--:-- --:--:--  205k
# {
#  "method": "GET",
#  "remote_addr": "127.0.0.1",
#  "remote_port": 44528,
#  "server_port": 8888,
#  "SslEnabled": false,
#  "content_length": -1,
#  "url": "/status",
#  "url_length": 7,
#  "local_uri_raw": "/status",
#  "num_headers": 3,
#  "version": "1.16"
#

curl localhost:8888/exit
# ....[ExitHandler]: Handling /exit request.
# Server stopped.
# Bye!
```
