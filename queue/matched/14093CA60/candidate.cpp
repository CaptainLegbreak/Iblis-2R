// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14093CA60
{
    Object_14093CA60();
    virtual ~Object_14093CA60();   // 0x000000014093B800
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14093CA60::Object_14093CA60() {}

// 0x000000014093CA60 thunk vdtor:Object_14093CA60
