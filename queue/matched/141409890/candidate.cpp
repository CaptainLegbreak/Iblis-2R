// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141409890
{
    Object_141409890();
    virtual ~Object_141409890();   // 0x00000001414098F0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141409890::Object_141409890() {}

// 0x0000000141409890 thunk vdtor:Object_141409890
