// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14072BD30
{
    Object_14072BD30();
    virtual ~Object_14072BD30();   // 0x000000014072BD90
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14072BD30::Object_14072BD30() {}

// 0x000000014072BD30 thunk vdtor:Object_14072BD30
