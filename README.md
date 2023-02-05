# Hello Civetweb Webserver

This project acts as a playground to gain experiences with the [CivetWeb] Embedded C/C++ web server as an option for the native presence-cube.

[CivetWeb]: https://civetweb.github.io/civetweb/

## Description

> [CivetWeb] is an easy to use, powerful, C/C++ embeddable web server with optional CGI, SSL and Lua support.
>
> CivetWeb can be used by developers as a library, to add web server functionality to an existing application. CivetWeb uses an MIT license.
>
> It can also be used by end users as a stand-alone web server. It is available as single executable, no installation is required.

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
