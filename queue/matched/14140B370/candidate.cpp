// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14140B370
{
    Object_14140B370();
    virtual ~Object_14140B370();   // 0x000000014140B3D0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14140B370::Object_14140B370() {}

// 0x000000014140B370 thunk vdtor:Object_14140B370
