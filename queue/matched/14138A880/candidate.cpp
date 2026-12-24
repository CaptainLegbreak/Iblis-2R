// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14138A880
{
    Object_14138A880();
    virtual ~Object_14138A880();   // 0x000000014138A8E0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14138A880::Object_14138A880() {}

// 0x000000014138A880 thunk vdtor:Object_14138A880
