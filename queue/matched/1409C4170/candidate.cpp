// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1409C4170
{
    Object_1409C4170();
    virtual ~Object_1409C4170();   // 0x00000001409BB1D0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1409C4170::Object_1409C4170() {}

// 0x00000001409C4170 thunk vdtor:Object_1409C4170
