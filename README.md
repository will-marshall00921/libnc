# libnc
## About
libnc is a simple GRBL-GCode ABI. The library additional provides several simple CLI GCode utility tools such as `ncmerge` and `nctranslate`, as well as a GUI tool `ncutil`.

### Author

Will Marshall
[will-marshall00921](https://github.com/will-marshall00921)

## Build & Install
The project uses the CMake build tool. Building the project requires CMake version 3.14 or later.

From the project root directory, the project may be built with the following commands:
```
$ cmake -B build -S .
$ cmake --build build
```

Installation is handled by CMake, in the directory specified by the `CMAKE_INSTALL_PREFIX` configuration argument. For example, the following command would configure the project to install in the `C:/libnc` directory:
```
$ cmake -B build -S . -DCMAKE_INSTALL_PREFIX="C:/libnc"
```

### Configuration Options
The following configuration options are made available by the project.
Option       | Description                                  | Default
-------------|----------------------------------------------|--------
LIBNC_STATIC | Enable a static build of the library API     | OFF
LIBNC_TESTS  | Enable building the libncapi tests           | ON
NCMERGE      | Enable building ncmerge                      | ON
NCTRANSLATE  | Enable building nctranslate                  | ON
NCROTATE     | Enable building ncrotate                     | ON
NCBREAK      | Enable building ncbreak                      | ON
NCMIRROR     | Enable building ncmirror                     | ON
NCUTIL       | Enable building ncutil, requires Qt6         | ON
LIBNC_DOCS   | Enable the libnc Doxygen documentation build | ON

## ncmerge
### Description
Combines GCode files into a single program, stripping any program end codes and inserting only one at the end.

### Usage
```
$ ncmerge -i [input_file_1 input_file_2 ... input_file_N] -o [output_file]
$ ncmerge -i [input_file_1] -r [repeat_count_1] [input_file_2] -r [repeat_count_2] [...] -o [output_file]
```

### Arguments
#### REQUIRED: -i, --input-path
Filepaths to GCode programs to merge. Files will be merged in the order they appear here.
#### REQUIRED: -o, --output-path
Filepath to save the merged program to.
#### -r, --repeated
Repeats the last file a given number of times.
#### -h, --help
Displays a help message.

## nctranslate
### Description
Translates absolute positions in a GCode program by offset (x,y,z).

### Usage
```
$ nctranslate -i [input_path] -o [output_path] -x [x_offset] -y [y_offset] -z [z_offset]
```

### Arguments
#### REQUIRED: -i, --input-path
Filepath to the source GCode program.

#### REQUIRED: -o, --output-path
Filepath to save the translated program at.

#### -x
The x-component of the desired translation in file units. The default value is 0.

#### -y
The y-component of the desired translation in file units. The default value is 0.

#### -z
The z-component of the desired translation in file units. The default value is 0.

#### -h, --help
Prints a help message.

## ncrotate
### Description
Rotates a G-Code program by a given angle around a specified direction and position.

### Usage
```
$ ncrotate -i [input_path] -o [output_path] -x [axis_x_position] -y [axis_y_position] -z [axis_z_position] -u [axis_x_direction] -v [axis_y_direction] -w [axis_z_direction] -r [rotation_angle]
```

### Arguments
#### REQUIRED: -i, --input-path
The filepath of the source GCode program.

#### REQUIRED: -o, --output-path
The filepath to save the rotated GCode program at.

#### REQUIRED: -r, --rotate-by
The desired rotation angle in degrees, using the right-hand-rule for directionality.

#### -x
The x-component of the axis origin position in file units. The default value is 0.

#### -y
The y-component of the axis origin position in file units. The default value is 0.

#### -z
The z-component of the axis origin position in file units. The default value is 0.

#### -u
The x-component of the rotation axis direction. The default is 0. At least one u, v, or w argument is required.

#### -v
The y-component of the rotation axis direction. The default is 0. At least one u, v, or w argument is required.

#### -w
The z-component of the rotation axis direction. The default is 0. At least one u, v, or w argument is required.

#### -h, --help
Prints a help message.

## ncbreak
Injects cooling pauses in a GCode program at a specified interval and length.

### Usage
```
$ ncbreak -i [input_path] -o [output_path] -e [cooling_interval] -d [cooling_time]
```

### Arguments
#### REQUIRED: -i, --input-file
Filepath of the GCode program to load.

#### REQUIRED: -o, --output-file
Filepath to save the resulting GCode program at.

#### REQUIRED: -e, --every
The number of seconds of active spindle time between cooling pauses.

#### REQUIRED: -d, --dwell
The number of seconds to pause for during a cooling pause.

#### -v, --verbose
Flag to enable verbose console output during processing.

#### -h, --help
Prints a help message.

## ncmirror
### Description
  Mirrors a GCode program over a specified plane.
### Usage
  ```
  $ ncmirror -i [input_path] -o [output_path] -x0 [reference_x_position] -y0 [reference_y_position] -z0 [reference_z_position] -nx [normal_x] -ny [normal_y] -nz [normal_z]
  ```
### Arguments
#### REQUIRED: -i, --input-file
Filepath of the GCode program to load.
#### REQUIRED: -o, --output-file
Filepath to save the resulting GCode program at.
#### -x0, --reference-x-position
The x-position of the mirror plane reference point.
#### -y0, --reference-y-position
The y-position of the mirror plane reference point.
#### -z0, --reference-z-position
The z-position of the mirror plane reference point.
#### -nx, --normal-x-component
The x-component of the mirror plane normal vector. When specified, a value must also be specified for the `-ny` argument. The default value is 1.
#### -ny, --normal-y-component
The y-component of the mirror plane normal vector. When specified, a value must also be specified for the `-nx` argument. The default value is 0.
#### -nz, --normal-z-component
The z-component of the mirror plane normal vector. The default value is 0.