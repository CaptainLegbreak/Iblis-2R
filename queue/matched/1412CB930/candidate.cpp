// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1412CB930
{
    Object_1412CB930();
    virtual ~Object_1412CB930();   // 0x00000001412CB990
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1412CB930::Object_1412CB930() {}

// 0x00000001412CB930 thunk vdtor:Object_1412CB930
