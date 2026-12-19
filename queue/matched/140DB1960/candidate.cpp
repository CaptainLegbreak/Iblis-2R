// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140DB1960
{
    virtual void Slot0();   // 0x0000000140DE1440
    virtual void Slot1();   // 0x0000000140D82740
    virtual void Slot2();   // 0x0000000140DE0010
    virtual void Slot3();   // 0x0000000140087430
    virtual void Slot4();   // 0x0000000140174200
    virtual void Slot5();   // 0x0000000140087430
    Object_140DB1960();
    virtual ~Object_140DB1960() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140DB1960::Object_140DB1960() {}

// 0x0000000140DB1960 thunk vdtor:Object_140DB1960
