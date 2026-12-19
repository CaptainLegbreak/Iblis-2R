// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140856A10
{
    virtual void Slot0();   // 0x00000001409A3330
    virtual void Slot1();   // 0x0000000140856A00
    Object_140856A10();
    virtual ~Object_140856A10() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140856A10::Object_140856A10() {}

// 0x0000000140856A10 thunk vdtor:Object_140856A10
