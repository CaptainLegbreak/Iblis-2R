// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_140766000
{
    Object_140766000();
    virtual ~Object_140766000() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140766000::Object_140766000() {}

// 0x0000000140766000 thunk vdtor:Object_140766000
