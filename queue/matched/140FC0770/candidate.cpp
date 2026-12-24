// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140FC0770
{
    Object_140FC0770();
    virtual ~Object_140FC0770();   // 0x0000000140EF5AA0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140FC0770::Object_140FC0770() {}

// 0x0000000140FC0770 thunk vdtor:Object_140FC0770
