// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1407E7CA0
{
    Object_1407E7CA0();
    virtual ~Object_1407E7CA0();   // 0x00000001407E7D00
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1407E7CA0::Object_1407E7CA0() {}

// 0x00000001407E7CA0 thunk vdtor:Object_1407E7CA0
