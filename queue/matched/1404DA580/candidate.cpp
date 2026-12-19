// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1406657F0
{
    virtual ~Object_1406657F0();   // 0x00000001406657F0
};

struct Object_1404DA580 : Object_1406657F0
{
    Object_1404DA580();
    ~Object_1404DA580() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_1404DA580::Object_1404DA580() {}

// 0x00000001404DA580 thunk vdtor:Object_1404DA580
