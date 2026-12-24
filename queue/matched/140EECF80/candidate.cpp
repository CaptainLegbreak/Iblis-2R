// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140EECF80
{
    Object_140EECF80();
    virtual ~Object_140EECF80();   // 0x0000000140EECFE0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140EECF80::Object_140EECF80() {}

// 0x0000000140EECF80 thunk vdtor:Object_140EECF80
