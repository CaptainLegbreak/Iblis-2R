// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1412C1EF0
{
    Object_1412C1EF0();
    virtual ~Object_1412C1EF0();   // 0x00000001412C1F50
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1412C1EF0::Object_1412C1EF0() {}

// 0x00000001412C1EF0 thunk vdtor:Object_1412C1EF0
