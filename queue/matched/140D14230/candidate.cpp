// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1406657F0
{
    virtual ~Object_1406657F0();   // 0x00000001406657F0
};

struct Object_140D14230 : Object_1406657F0
{
    Object_140D14230();
    ~Object_140D14230() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140D14230::Object_140D14230() {}

// 0x0000000140D14230 thunk vdtor:Object_140D14230
