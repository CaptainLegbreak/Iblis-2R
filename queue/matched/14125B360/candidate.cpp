// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14125B360
{
    Object_14125B360();
    virtual ~Object_14125B360();   // 0x000000014125B3C0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14125B360::Object_14125B360() {}

// 0x000000014125B360 thunk vdtor:Object_14125B360
