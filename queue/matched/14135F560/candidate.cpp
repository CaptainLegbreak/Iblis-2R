// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14135F560
{
    Object_14135F560();
    virtual ~Object_14135F560();   // 0x000000014135F630
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14135F560::Object_14135F560() {}

// 0x000000014135F560 thunk vdtor:Object_14135F560
