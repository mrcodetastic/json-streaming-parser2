// Minimal Print.h shim
#ifndef PRINT_STUB_H
#define PRINT_STUB_H

#include <stddef.h>
#include <stdint.h>

class Print {
  public:
    virtual size_t write(uint8_t ch) { (void)ch; return 1; }
    virtual size_t write(const uint8_t *buffer, size_t size) { (void)buffer; return size; }
    virtual int availableForWrite() { return 0; }
    virtual ~Print() {}
};

#endif // PRINT_STUB_H
