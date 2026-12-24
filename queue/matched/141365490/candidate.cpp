// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141365490
{
    Object_141365490();
    virtual ~Object_141365490();   // 0x00000001413654F0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141365490::Object_141365490() {}

// 0x0000000141365490 thunk vdtor:Object_141365490
