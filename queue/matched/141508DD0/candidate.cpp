// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141508DD0
{
    Object_141508DD0();
    virtual ~Object_141508DD0();   // 0x0000000141508E30
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141508DD0::Object_141508DD0() {}

// 0x0000000141508DD0 thunk vdtor:Object_141508DD0
