// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140944F00
{
    Object_140944F00();
    virtual ~Object_140944F00();   // 0x00000001409456D0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140944F00::Object_140944F00() {}

// 0x0000000140944F00 thunk vdtor:Object_140944F00
