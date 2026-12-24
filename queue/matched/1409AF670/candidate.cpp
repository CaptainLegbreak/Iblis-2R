// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1409AF670
{
    Object_1409AF670();
    virtual ~Object_1409AF670();   // 0x00000001409C2FC0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1409AF670::Object_1409AF670() {}

// 0x00000001409AF670 thunk vdtor:Object_1409AF670
