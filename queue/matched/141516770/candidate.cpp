// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141516770
{
    Object_141516770();
    virtual ~Object_141516770();   // 0x0000000141516840
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141516770::Object_141516770() {}

// 0x0000000141516770 thunk vdtor:Object_141516770
