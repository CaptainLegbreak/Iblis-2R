// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140855EC0
{
    virtual void Slot0();   // 0x000000014098A380
    virtual void Slot1();   // 0x000000014005F400
    Object_140855EC0();
    virtual ~Object_140855EC0() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140855EC0::Object_140855EC0() {}

// 0x0000000140855EC0 thunk vdtor:Object_140855EC0
