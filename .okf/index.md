---
okf_version: "0.2"
---

# ext-chardev

Linux character device requests that have no C library, bound 1:1. Version 0.12.0. Linux only.

# API

* [Requests](api/requests.md) — What is bound per header, how results and errno come back.

# Architecture

* [Buffers](architecture/buffers.md) — The two struct boxes, who owns which memory, and the length rules.

# Runbooks

* [Build, install, test](runbooks/build.md) — Installer, bus tests by environment variable.
