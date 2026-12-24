// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140D2D690
{
    virtual void Slot0();   // 0x0000000140D5D170
    virtual void Slot1();   // 0x0000000140CFE470
    virtual void Slot2();   // 0x0000000140D5BD40
    virtual void Slot3();   // 0x0000000140078600
    virtual void Slot4();   // 0x00000001401455C0
    virtual void Slot5();   // 0x0000000140078600
    Object_140D2D690();
    virtual ~Object_140D2D690() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140D2D690::Object_140D2D690() {}

// 0x0000000140D2D690 thunk vdtor:Object_140D2D690
