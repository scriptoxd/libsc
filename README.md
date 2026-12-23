# libsc (libsugarcube)

Main shared library used by SugarCube (binsc) binaries. You can view the binsc repository [here](https://github.com/scriptoxd/binsc).

**Note:** This is a work in progress and is under active development.


## Dependencies

To compile and install `libsc`, make sure you have the following development libraries and tools installed:

- `gcc` and `make`
- `pkg-config`
- `libcdio-dev`
- `ncurses-dev`
- `libpulse-dev`

On Debian/Ubuntu:
```bash
sudo apt install build-essential pkg-config libcdio-dev libncurses-dev libpulse-dev
```

Commands for other distributions will be added later.

## Compile

To compile `libsc`, simply run:

```bash
make
```

To verify exported symbols:

```bash
make symbols
```

## Install / Uninstall

By default, `make` installs `libsc` into `/usr/local`. To install, simply run:

```bash
make install
```

To uninstall:

```bash
make uninstall
```

**Note:** Because `/usr/local` is a system directory, you may need `sudo` to install or uninstall `libsc`. If you do not want to use `sudo`, override the `PREFIX` environment variable when installing or uninstalling:

```bash
PREFIX=~/.local make install
PREFIX=~/.local make uninstall
```

Alternatively, you can `export` the environment variable:

```bash
export PREFIX="$HOME/.local"
```

This uses your local directory. However, `pkg-config` and the `linker` do not search this directory by default, so you must also `export` the following environment variables for compilation:

```bash
export PKG_CONFIG_PATH="$HOME/.local/lib/pkg-config:$PKG_CONFIG_PATH"
export LD_LIBRARY_PATH="$HOME/.local/lib:$LD_LIBRARY_PATH"
```

## Roadmap

- Implement a ring buffer module.
- Update the CDIO reading logic to read multiple sectors at a time.
- Switch from PulseAudio Simple to the async PulseAudio API.
- Update the API based on the needs of the binaries (such as `sccdio` and `scshout`).
