// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141456540
{
    virtual void Slot0();   // 0x0000000141456450
    virtual void Slot1();   // 0x0000000141456430
    Object_141456540();
    virtual ~Object_141456540() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141456540::Object_141456540() {}

// 0x0000000141456540 thunk vdtor:Object_141456540
