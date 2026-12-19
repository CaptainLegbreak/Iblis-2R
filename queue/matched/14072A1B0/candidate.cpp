// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14072A1B0
{
    Object_14072A1B0();
    virtual ~Object_14072A1B0();   // 0x000000014072A210
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14072A1B0::Object_14072A1B0() {}

// 0x000000014072A1B0 thunk vdtor:Object_14072A1B0
