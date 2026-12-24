// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141040960
{
    virtual ~Object_141040960();   // 0x0000000141040960
};

struct Object_140FCAAF0 : Object_141040960
{
    Object_140FCAAF0();
    ~Object_140FCAAF0() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140FCAAF0::Object_140FCAAF0() {}

// 0x0000000140FCAAF0 thunk vdtor:Object_140FCAAF0
