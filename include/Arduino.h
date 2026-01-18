// Minimal Arduino.h shim for native builds
#ifndef ARDUINO_STUB_H
#define ARDUINO_STUB_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef bool boolean;

#define HIGH 0
#define LOW 1

using byte = uint8_t;

#endif // ARDUINO_STUB_H
