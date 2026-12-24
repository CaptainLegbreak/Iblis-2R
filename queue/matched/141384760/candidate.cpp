// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141384760
{
    Object_141384760();
    virtual ~Object_141384760();   // 0x00000001413847C0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141384760::Object_141384760() {}

// 0x0000000141384760 thunk vdtor:Object_141384760
