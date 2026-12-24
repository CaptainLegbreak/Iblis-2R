// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141336160
{
    Object_141336160();
    virtual ~Object_141336160();   // 0x00000001413361C0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141336160::Object_141336160() {}

// 0x0000000141336160 thunk vdtor:Object_141336160
