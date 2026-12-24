# learning-d-bus
To be more specific, we will learn D-Bus by using sd-bus library.  

Each example directory will contain 2 directories (server & client). This make each example very minimalist and let me progressively test how sd-bus behave.  
```
example00/
├── README.md/
├── client/
│   ├── main.c
│   └── ...
└── server/
    ├── main.c
    └── ...
```

## Running

```bash
# Install systemd development headers.
sudo dnf install systemd-devel

# Compile example.
clang -o main main.c -lsystemd

# Run example.
./main
```

Remember to adapt to your OS and compiler.  

## references
- https://www.man7.org/linux/man-pages/man3/sd_bus_open.3.html
- https://dbus.freedesktop.org/doc/dbus-specification.html
- https://www.freedesktop.org/software/systemd/man/latest/sd-bus.html
- https://0pointer.net/blog/the-new-sd-bus-api-of-systemd.html
- https://www.man7.org/linux/man-pages/man3/SD_BUS_VTABLE_START.3.html
- https://man7.org/linux/man-pages/man3/sd_bus_get_property.3.html
- https://www.man7.org/linux/man-pages/man3/sd_bus_message_read.3.html
