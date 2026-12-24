// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1410A15C0
{
    virtual ~Object_1410A15C0();   // 0x00000001410A15C0
};

struct Object_1410A2F20 : Object_1410A15C0
{
    Object_1410A2F20();
    ~Object_1410A2F20() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1410A2F20::Object_1410A2F20() {}

// 0x00000001410A2F20 thunk vdtor:Object_1410A2F20
