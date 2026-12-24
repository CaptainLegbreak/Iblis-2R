// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140ECC3F0
{
    Object_140ECC3F0();
    virtual ~Object_140ECC3F0();   // 0x0000000140ECC450
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140ECC3F0::Object_140ECC3F0() {}

// 0x0000000140ECC3F0 thunk vdtor:Object_140ECC3F0
