// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141306740
{
    Object_141306740();
    virtual ~Object_141306740();   // 0x00000001412FA380
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141306740::Object_141306740() {}

// 0x0000000141306740 thunk vdtor:Object_141306740
