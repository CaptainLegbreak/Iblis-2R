// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141211400
{
    Object_141211400();
    virtual ~Object_141211400();   // 0x0000000141211460
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141211400::Object_141211400() {}

// 0x0000000141211400 thunk vdtor:Object_141211400
