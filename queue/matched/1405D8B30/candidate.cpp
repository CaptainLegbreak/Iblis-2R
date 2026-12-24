// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1405D8B30
{
    Object_1405D8B30();
    virtual ~Object_1405D8B30() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1405D8B30::Object_1405D8B30() {}

// 0x00000001405D8B30 thunk vdtor:Object_1405D8B30
