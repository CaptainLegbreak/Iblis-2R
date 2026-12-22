// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1400874E0
{
    virtual void Destroy();   // 0x00000001400784A0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4();   // 0x000000014005F330
    virtual void Slot5();   // 0x0000000140087610
    virtual void Slot6();   // 0x000000014006C750
    virtual void Slot7();   // 0x00000001400875F0
    Object_1400874E0();
    virtual ~Object_1400874E0() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1400874E0::Object_1400874E0() {}

// 0x00000001400874E0 thunk vdtor:Object_1400874E0
