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
