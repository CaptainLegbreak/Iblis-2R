// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140855210
{
    virtual void Slot0();   // 0x000000014099B380
    virtual void Slot1();   // 0x0000000140855200
    Object_140855210();
    virtual ~Object_140855210() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140855210::Object_140855210() {}

// 0x0000000140855210 thunk vdtor:Object_140855210
