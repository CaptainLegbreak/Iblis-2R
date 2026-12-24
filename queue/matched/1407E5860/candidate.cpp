// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1407E5860
{
    virtual void Slot0();   // 0x00000001409306F0
    virtual void Slot1();   // 0x00000001407E5850
    Object_1407E5860();
    virtual ~Object_1407E5860() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1407E5860::Object_1407E5860() {}

// 0x00000001407E5860 thunk vdtor:Object_1407E5860
