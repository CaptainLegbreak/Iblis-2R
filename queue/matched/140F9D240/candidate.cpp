// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140F9D240
{
    Object_140F9D240();
    virtual ~Object_140F9D240();   // 0x0000000140F9CF70
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140F9D240::Object_140F9D240() {}

// 0x0000000140F9D240 thunk vdtor:Object_140F9D240
