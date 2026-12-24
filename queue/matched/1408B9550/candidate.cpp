// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1408B9550
{
    Object_1408B9550();
    virtual ~Object_1408B9550() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1408B9550::Object_1408B9550() {}

// 0x00000001408B9550 thunk vdtor:Object_1408B9550
