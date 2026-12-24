// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14095E9A0
{
    Object_14095E9A0();
    virtual ~Object_14095E9A0();   // 0x000000014095EA00
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14095E9A0::Object_14095E9A0() {}

// 0x000000014095E9A0 thunk vdtor:Object_14095E9A0
