// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141286300
{
    Object_141286300();
    virtual ~Object_141286300();   // 0x00000001412FE470
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141286300::Object_141286300() {}

// 0x0000000141286300 thunk vdtor:Object_141286300
