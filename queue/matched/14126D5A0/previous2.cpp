// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_14126D5A0
{
    Object_14126D5A0();
    virtual ~Object_14126D5A0();   // 0x000000014126D6F0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_14126D5A0::Object_14126D5A0() {}

// 0x000000014126D5A0 thunk vdtor:Object_14126D5A0
