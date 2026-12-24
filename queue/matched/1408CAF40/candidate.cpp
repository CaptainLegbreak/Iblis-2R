// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1408CAF40
{
    Object_1408CAF40();
    virtual ~Object_1408CAF40();   // 0x00000001408C77E0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1408CAF40::Object_1408CAF40() {}

// 0x00000001408CAF40 thunk vdtor:Object_1408CAF40
