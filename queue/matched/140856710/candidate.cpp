// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140856710
{
    Object_140856710();
    virtual ~Object_140856710();   // 0x00000001408566A0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140856710::Object_140856710() {}

// 0x0000000140856710 thunk vdtor:Object_140856710
