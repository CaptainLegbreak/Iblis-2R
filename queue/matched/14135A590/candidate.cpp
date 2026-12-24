// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14135A590
{
    Object_14135A590();
    virtual ~Object_14135A590();   // 0x000000014135A5F0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14135A590::Object_14135A590() {}

// 0x000000014135A590 thunk vdtor:Object_14135A590
