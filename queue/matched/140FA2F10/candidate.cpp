// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140FA2F10
{
    Object_140FA2F10();
    virtual ~Object_140FA2F10();   // 0x0000000140FA2F70
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140FA2F10::Object_140FA2F10() {}

// 0x0000000140FA2F10 thunk vdtor:Object_140FA2F10
