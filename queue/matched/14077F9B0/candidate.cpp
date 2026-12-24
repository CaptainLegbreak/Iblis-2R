// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14077F9B0
{
    Object_14077F9B0();
    virtual ~Object_14077F9B0() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14077F9B0::Object_14077F9B0() {}

// 0x000000014077F9B0 thunk vdtor:Object_14077F9B0
