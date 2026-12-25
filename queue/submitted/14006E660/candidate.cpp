// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14006E660
{
    Object_14006E660();
    virtual ~Object_14006E660() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14006E660::Object_14006E660() {}

// 0x000000014006E660 thunk vdtor:Object_14006E660
