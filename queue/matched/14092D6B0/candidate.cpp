// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14092D6B0
{
    Object_14092D6B0();
    virtual ~Object_14092D6B0();   // 0x0000000140933A30
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14092D6B0::Object_14092D6B0() {}

// 0x000000014092D6B0 thunk vdtor:Object_14092D6B0
