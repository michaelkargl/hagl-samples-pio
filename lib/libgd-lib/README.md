# libglib-lib

This is a platform io wrapper around libgd.

## Build Flags

The recommended build flags are provided via the documentation
yet not explained

### Mandatory

| flag | description  | install                  |
|------|--------------|--------------------------|
| -lm  | math library |                          |
| -lgd | libgd        | `apt install libgd-dev`  |
| -lz  | zlib         | `apt install zlib1g-dev` |

### Optional

| flag   | description  | install                   |
|--------|--------------|---------------------------|
| -ljpeg | jpeg library | `apt install libjpeg-dev` |
| -lpng  | png library  | `apt install libpng-dev`  |
