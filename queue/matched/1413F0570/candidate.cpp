// A compiler-made scalar deleting destructor over an out-of-line destructor: the class, a constructor the
// compiler emits its vtable from, and the deleting destructor the judge compares (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1413F0570
{
    Object_1413F0570();
    virtual ~Object_1413F0570();   // 0x00000001413F05D0
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1413F0570::Object_1413F0570() {}

// 0x00000001413F0570 thunk vdtor:Object_1413F0570
