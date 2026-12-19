// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1414F3480
{
    Object_1414F3480();
    virtual ~Object_1414F3480();   // 0x00000001414F34E0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1414F3480::Object_1414F3480() {}

// 0x00000001414F3480 thunk vdtor:Object_1414F3480
