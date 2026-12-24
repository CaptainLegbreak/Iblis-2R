// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1410EC040
{
    virtual void Slot0();   // 0x00000001410EB7E0
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16();   // 0x00000001410EC0A0
    virtual void Slot17();   // 0x00000001410EC030
    virtual void Slot18();   // 0x0000000140078600
    Object_1410EC040();
    virtual ~Object_1410EC040() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1410EC040::Object_1410EC040() {}

// 0x00000001410EC040 thunk vdtor:Object_1410EC040
