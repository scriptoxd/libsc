# libsc (libsugarcube)

Main shared library used by the SugarCube HiFi suite. You can view the binary repository [here](https://github.com/scriptoxd/binsc).


## Dependencies

To build and install `libsc`, make sure you have the following development libraries and tools installed:

- `gcc` and `make`
- `pkg-config`
- `libcdio-dev`
- `ncurses-dev`
- `libpulse-dev`

On Debian/Ubuntu:
```bash
sudo apt install build-essential pkg-config libcdio-dev libncurses-dev libpulse-dev
```

## Compile

To compile libsc, simply run:

```bash
make
```

To verify exported symbols:

```bash
make symbols
```

## Install / Uninstall

The make script installs libsc into /usr/local. To install, simply run:

```bash
make install
```

To uninstall:

```bash
make uninstall
```
