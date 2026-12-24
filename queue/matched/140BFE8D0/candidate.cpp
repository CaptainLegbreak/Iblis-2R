// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140BFE8D0
{
    Object_140BFE8D0();
    virtual ~Object_140BFE8D0();   // 0x0000000140B8C150
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140BFE8D0::Object_140BFE8D0() {}

// 0x0000000140BFE8D0 thunk vdtor:Object_140BFE8D0
