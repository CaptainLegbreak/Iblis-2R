// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140EF3480
{
    Object_140EF3480();
    virtual ~Object_140EF3480();   // 0x0000000140EF34E0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140EF3480::Object_140EF3480() {}

// 0x0000000140EF3480 thunk vdtor:Object_140EF3480
