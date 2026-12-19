// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14051F000
{
    Object_14051F000();
    virtual ~Object_14051F000() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14051F000::Object_14051F000() {}

// 0x000000014051F000 thunk vdtor:Object_14051F000
