// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1404EE7D0
{
    Object_1404EE7D0();
    virtual ~Object_1404EE7D0();   // 0x00000001404EE5D0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1404EE7D0::Object_1404EE7D0() {}

// 0x00000001404EE7D0 thunk vdtor:Object_1404EE7D0
