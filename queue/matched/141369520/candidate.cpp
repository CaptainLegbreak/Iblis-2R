// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141369520
{
    Object_141369520();
    virtual ~Object_141369520();   // 0x00000001413919A0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141369520::Object_141369520() {}

// 0x0000000141369520 thunk vdtor:Object_141369520
