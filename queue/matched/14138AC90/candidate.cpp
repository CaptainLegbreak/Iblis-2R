// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14138AC90
{
    Object_14138AC90();
    virtual ~Object_14138AC90();   // 0x000000014138ACF0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14138AC90::Object_14138AC90() {}

// 0x000000014138AC90 thunk vdtor:Object_14138AC90
