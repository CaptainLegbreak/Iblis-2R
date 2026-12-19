// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14136E280
{
    Object_14136E280();
    virtual ~Object_14136E280();   // 0x0000000141409250
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14136E280::Object_14136E280() {}

// 0x000000014136E280 thunk vdtor:Object_14136E280
