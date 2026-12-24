// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140796E90
{
    Object_140796E90();
    virtual ~Object_140796E90();   // 0x000000014078ED00
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140796E90::Object_140796E90() {}

// 0x0000000140796E90 thunk vdtor:Object_140796E90
