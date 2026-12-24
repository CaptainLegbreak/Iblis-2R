// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141285FB0
{
    Object_141285FB0();
    virtual ~Object_141285FB0() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141285FB0::Object_141285FB0() {}

// 0x0000000141285FB0 thunk vdtor:Object_141285FB0
