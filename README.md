# Tex

A small text editor written in C.

## Dependencies

- SDL2
- SDL2_ttf
- Fontconfig
- GCC
- pkgconf

On Arch BTW:

```sh
sudo pacman -S sdl2 sdl2_ttf fontconfig gcc pkgconf --needed
```

## Build

```sh
gcc -o build build.c -O3
./build tex install
```

## Run

```sh
tex
tex file.txt
```

## Options

```text
-h, --help       Show help
-v, --version    Show version
```
## Configuration
```text
Configuration is written in lua.
entry point: $HOME/.config/tex/init.lua

default options:
```
```lua
editor = {
    font = "Iosevka Nerd Font",
    font_size = 18,

    padding_x = 10,
    padding_y = 10,

    tabstop = 2,

    background = "#1d2021",
    foreground = "#e0def4"
}
```

