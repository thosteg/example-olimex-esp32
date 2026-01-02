# Overview

Small example for Olimex ESP32-C6, adapted from ESP-32 example programs.

It just strobe-blinks the onboard LED. If the onboard button is pressed, the LED forced on.

![image](doc/IMG_0152.jpg)



## Prerequisites

The ESP development toolkit must have been installed.

See:

[Espressif ESP32 C6 Documentation (including installation guide)](https://docs.espressif.com/projects/esp-idf/en/v5.5.2/esp32c6/)

## How to run

The general steps are:

- Build the software
- Deploy to the device

Assuming the development toolkit to have been installed in `~/dev/esp`, load the environment:

```
. ~/dev/esp/export.sh
```

Build and deploy the device:

```
make configure
make build
make flash
```

or

```
make all
```

## Debugging

To connect to the device and show debugging information:

```
make monitor
```

Note unfortunately you may NOT BE ABLE to easily cancel (`CTRL-C` or `CTRL-]`).

To end the monitor, for now, possibly on a second terminal: 

```
make kill-monitor
```

## Cleanup

To reset all local configuration files and delete built objects:

```
make clean
```

To erase the ESP32:

```
make erase
```

## Further documentation

- [Olimex ESP32-DevKit-LiPo product page](https://www.olimex.com/Products/IoT/ESP32/ESP32-DevKit-LiPo/open-source-hardware)
- [Hardware documentation](https://github.com/OLIMEX/ESP32-DevKit-LiPo)
