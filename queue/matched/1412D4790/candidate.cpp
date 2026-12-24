// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1412D4790
{
    Object_1412D4790();
    virtual ~Object_1412D4790();   // 0x00000001412D4860
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1412D4790::Object_1412D4790() {}

// 0x00000001412D4790 thunk vdtor:Object_1412D4790
