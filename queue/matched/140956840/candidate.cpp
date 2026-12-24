// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140956840
{
    Object_140956840();
    virtual ~Object_140956840();   // 0x00000001409568A0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140956840::Object_140956840() {}

// 0x0000000140956840 thunk vdtor:Object_140956840
