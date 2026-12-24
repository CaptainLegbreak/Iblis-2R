// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1407E4E40
{
    Object_1407E4E40();
    virtual ~Object_1407E4E40();   // 0x00000001407E4D70
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1407E4E40::Object_1407E4E40() {}

// 0x00000001407E4E40 thunk vdtor:Object_1407E4E40
