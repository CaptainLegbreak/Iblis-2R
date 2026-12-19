// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140F84500
{
    virtual void Slot0();   // 0x000000014104E6B0
    Object_140F84500();
    virtual ~Object_140F84500() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140F84500::Object_140F84500() {}

// 0x0000000140F84500 thunk vdtor:Object_140F84500
