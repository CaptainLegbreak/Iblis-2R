// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1405D8B90
{
    Object_1405D8B90();
    virtual ~Object_1405D8B90();   // 0x00000001405D8BF0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1405D8B90::Object_1405D8B90() {}

// 0x00000001405D8B90 thunk vdtor:Object_1405D8B90
