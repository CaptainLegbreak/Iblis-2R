// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1409345E0
{
    virtual ~Object_1409345E0();   // 0x00000001409345E0
};

struct Object_140932AC0 : Object_1409345E0
{
    Object_140932AC0();
    ~Object_140932AC0() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140932AC0::Object_140932AC0() {}

// 0x0000000140932AC0 thunk vdtor:Object_140932AC0
