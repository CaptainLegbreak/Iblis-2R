// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1410A1560
{
    Object_1410A1560();
    virtual ~Object_1410A1560();   // 0x00000001410A15C0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1410A1560::Object_1410A1560() {}

// 0x00000001410A1560 thunk vdtor:Object_1410A1560
