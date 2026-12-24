// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140EEB260
{
    Object_140EEB260();
    virtual ~Object_140EEB260();   // 0x0000000140EEB2C0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140EEB260::Object_140EEB260() {}

// 0x0000000140EEB260 thunk vdtor:Object_140EEB260
