// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141423850
{
    Object_141423850();
    virtual ~Object_141423850();   // 0x00000001414238B0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141423850::Object_141423850() {}

// 0x0000000141423850 thunk vdtor:Object_141423850
