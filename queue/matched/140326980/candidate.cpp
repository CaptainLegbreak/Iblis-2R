// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140326980
{
    Object_140326980();
    virtual ~Object_140326980() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140326980::Object_140326980() {}

// 0x0000000140326980 thunk vdtor:Object_140326980
