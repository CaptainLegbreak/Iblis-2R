// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141385950
{
    Object_141385950();
    virtual ~Object_141385950();   // 0x00000001413859B0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141385950::Object_141385950() {}

// 0x0000000141385950 thunk vdtor:Object_141385950
