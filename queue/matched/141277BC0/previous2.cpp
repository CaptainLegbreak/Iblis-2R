// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141277BC0
{
    Object_141277BC0();
    virtual ~Object_141277BC0();   // 0x0000000141277C20
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141277BC0::Object_141277BC0() {}

// 0x0000000141277BC0 thunk vdtor:Object_141277BC0
