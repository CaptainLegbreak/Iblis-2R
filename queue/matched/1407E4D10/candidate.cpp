// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1407E4D10
{
    virtual void Slot0();   // 0x00000001409177E0
    virtual void Slot1();   // 0x0000000140181BA0
    Object_1407E4D10();
    virtual ~Object_1407E4D10() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1407E4D10::Object_1407E4D10() {}

// 0x00000001407E4D10 thunk vdtor:Object_1407E4D10
