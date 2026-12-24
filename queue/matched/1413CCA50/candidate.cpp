// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1413CCA50
{
    virtual void Slot0();   // 0x00000001413CCA40
    virtual void Slot1();   // 0x00000001413C7DF0
    Object_1413CCA50();
    virtual ~Object_1413CCA50() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1413CCA50::Object_1413CCA50() {}

// 0x00000001413CCA50 thunk vdtor:Object_1413CCA50
