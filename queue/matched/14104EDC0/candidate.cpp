// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1410C4C30
{
    virtual ~Object_1410C4C30();   // 0x00000001410C4C30
};

struct Object_14104EDC0 : Object_1410C4C30
{
    Object_14104EDC0();
    ~Object_14104EDC0() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14104EDC0::Object_14104EDC0() {}

// 0x000000014104EDC0 thunk vdtor:Object_14104EDC0
