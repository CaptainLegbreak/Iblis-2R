// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1409A4C90
{
    Object_1409A4C90();
    virtual ~Object_1409A4C90() {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1409A4C90::Object_1409A4C90() {}

// 0x00000001409A4C90 thunk vdtor:Object_1409A4C90
