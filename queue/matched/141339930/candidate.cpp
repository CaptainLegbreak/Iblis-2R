// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141339930
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    Object_141339930();
    virtual ~Object_141339930() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141339930::Object_141339930() {}

// 0x0000000141339930 thunk vdtor:Object_141339930
