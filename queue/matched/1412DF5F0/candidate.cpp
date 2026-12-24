// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1412DF5F0
{
    Object_1412DF5F0();
    virtual ~Object_1412DF5F0();   // 0x000000014137BA30
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1412DF5F0::Object_1412DF5F0() {}

// 0x00000001412DF5F0 thunk vdtor:Object_1412DF5F0
