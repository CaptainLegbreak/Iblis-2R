// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1405F5EB0
{
    virtual ~Object_1405F5EB0();   // 0x00000001405F5EB0
};

struct Object_140161180 : Object_1405F5EB0
{
    Object_140161180();
    ~Object_140161180() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140161180::Object_140161180() {}

// 0x0000000140161180 thunk vdtor:Object_140161180
