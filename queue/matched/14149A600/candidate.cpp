// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14149A600
{
    Object_14149A600();
    virtual ~Object_14149A600();   // 0x000000014149A6E0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14149A600::Object_14149A600() {}

// 0x000000014149A600 thunk vdtor:Object_14149A600
