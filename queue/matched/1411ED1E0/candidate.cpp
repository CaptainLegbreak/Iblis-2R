// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1411ED1E0
{
    Object_1411ED1E0();
    virtual ~Object_1411ED1E0();   // 0x00000001411ED240
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1411ED1E0::Object_1411ED1E0() {}

// 0x00000001411ED1E0 thunk vdtor:Object_1411ED1E0
