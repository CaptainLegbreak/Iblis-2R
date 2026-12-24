// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141391D00
{
    Object_141391D00();
    virtual ~Object_141391D00();   // 0x0000000141391D60
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141391D00::Object_141391D00() {}

// 0x0000000141391D00 thunk vdtor:Object_141391D00
