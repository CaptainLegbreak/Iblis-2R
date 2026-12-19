// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141200F80
{
    Object_141200F80();
    virtual ~Object_141200F80();   // 0x0000000141200FE0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141200F80::Object_141200F80() {}

// 0x0000000141200F80 thunk vdtor:Object_141200F80
