// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1411D4BA0
{
    Object_1411D4BA0();
    virtual ~Object_1411D4BA0();   // 0x00000001411D4C00
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1411D4BA0::Object_1411D4BA0() {}

// 0x00000001411D4BA0 thunk vdtor:Object_1411D4BA0
