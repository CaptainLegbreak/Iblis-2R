// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1401F5100
{
    Object_1401F5100();
    virtual ~Object_1401F5100();   // 0x00000001401F4E30
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1401F5100::Object_1401F5100() {}

// 0x00000001401F5100 thunk vdtor:Object_1401F5100
