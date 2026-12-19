// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14140D890
{
    Object_14140D890();
    virtual ~Object_14140D890();   // 0x000000014140D8F0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14140D890::Object_14140D890() {}

// 0x000000014140D890 thunk vdtor:Object_14140D890
