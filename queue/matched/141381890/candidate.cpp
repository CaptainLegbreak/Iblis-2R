// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141381890
{
    Object_141381890();
    virtual ~Object_141381890();   // 0x00000001413818F0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141381890::Object_141381890() {}

// 0x0000000141381890 thunk vdtor:Object_141381890
