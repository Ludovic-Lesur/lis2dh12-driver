# Description

This repository contains the **LIS2DH12** accelerometer sensor driver.

# Dependencies

The driver relies on:

* An external `types.h` header file defining the **standard C types** of the targeted MCU.
* The **embedded utility functions** defined in the [embedded-utils](https://github.com/Ludovic-Lesur/embedded-utils) repository.

Here is the versions compatibility table:

| **lis2dh12-driver** | **embedded-utils** |
|:---:|:---:|
| [sw1.0](https://github.com/Ludovic-Lesur/lis2dh12-driver/releases/tag/sw1.0) | >= [sw7.0](https://github.com/Ludovic-Lesur/embedded-utils/releases/tag/sw7.0) |

# Compilation flags

| **Flag name** | **Value** | **Description** |
|:---:|:---:|:---:|
| `LIS2DH12_DRIVER_DISABLE_FLAGS_FILE` | `defined` / `undefined` | Disable the `lis2dh12_driver_flags.h` header file inclusion when compilation flags are given in the project settings or by command line. |
| `LIS2DH12_DRIVER_DISABLE` | `defined` / `undefined` | Disable the LIS2DH12 driver. |
| `LIS2DH12_DRIVER_I2C_ERROR_BASE_LAST` | `<value>` | Last error base of the low level I2C driver. |

# Build

A static library can be compiled by command line with `cmake`.

```bash
mkdir build
cd build
cmake -DCMAKE_TOOLCHAIN_FILE="<toolchain_file_path>" \
      -DTOOLCHAIN_PATH="<arm-none-eabi-gcc_path>" \
      -DTYPES_PATH="<types_file_path>" \
      -DEMBEDDED_UTILS_PATH="<embedded-utils_path>" \
      -DsLIS2DH12_DRIVER_I2C_ERROR_BASE_LAST=0 \
      -G "Unix Makefiles" ..
make all
```
