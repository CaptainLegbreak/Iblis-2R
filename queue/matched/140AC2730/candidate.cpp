// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140AC2730
{
    Object_140AC2730();
    virtual ~Object_140AC2730() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140AC2730::Object_140AC2730() {}

// 0x0000000140AC2730 thunk vdtor:Object_140AC2730
