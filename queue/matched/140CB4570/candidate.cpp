// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_1406657F0
{
    virtual ~Object_1406657F0();   // 0x00000001406657F0
};

struct Object_140CB4570 : Object_1406657F0
{
    Object_140CB4570();
    ~Object_140CB4570() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140CB4570::Object_140CB4570() {}

// 0x0000000140CB4570 thunk vdtor:Object_140CB4570
