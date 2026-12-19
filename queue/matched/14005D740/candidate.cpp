// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14005D740
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    Object_14005D740();
    virtual ~Object_14005D740() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14005D740::Object_14005D740() {}

// 0x000000014005D740 thunk vdtor:Object_14005D740
