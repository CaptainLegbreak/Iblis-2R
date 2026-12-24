// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14005D720
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    Object_14005D720();
    virtual ~Object_14005D720() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14005D720::Object_14005D720() {}

// 0x000000014005D720 thunk vdtor:Object_14005D720
