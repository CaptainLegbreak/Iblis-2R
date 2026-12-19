// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140801C40
{
    Object_140801C40();
    virtual ~Object_140801C40() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140801C40::Object_140801C40() {}

// 0x0000000140801C40 thunk vdtor:Object_140801C40
