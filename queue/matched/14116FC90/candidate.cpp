// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14116FC90
{
    Object_14116FC90();
    virtual ~Object_14116FC90() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14116FC90::Object_14116FC90() {}

// 0x000000014116FC90 thunk vdtor:Object_14116FC90
