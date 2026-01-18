// Minimal Stream.h shim
#ifndef STREAM_STUB_H
#define STREAM_STUB_H

#include "Print.h"

class Stream : public Print {
  public:
    virtual int available() { return 0; }
    virtual int read() { return -1; }
    virtual int peek() { return -1; }
    virtual void flush() { }
};

#endif // STREAM_STUB_H
