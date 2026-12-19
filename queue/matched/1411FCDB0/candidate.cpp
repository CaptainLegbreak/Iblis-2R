// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1411FCDB0
{
    Object_1411FCDB0();
    virtual ~Object_1411FCDB0();   // 0x00000001411FCE10
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1411FCDB0::Object_1411FCDB0() {}

// 0x00000001411FCDB0 thunk vdtor:Object_1411FCDB0
