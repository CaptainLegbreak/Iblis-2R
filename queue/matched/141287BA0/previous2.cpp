// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141287BA0
{
    Object_141287BA0();
    virtual ~Object_141287BA0();   // 0x0000000141287C00
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141287BA0::Object_141287BA0() {}

// 0x0000000141287BA0 thunk vdtor:Object_141287BA0
