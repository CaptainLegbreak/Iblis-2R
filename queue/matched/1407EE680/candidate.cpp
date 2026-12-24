// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1407EE680
{
    Object_1407EE680();
    virtual ~Object_1407EE680();   // 0x00000001407ED5E0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1407EE680::Object_1407EE680() {}

// 0x00000001407EE680 thunk vdtor:Object_1407EE680
