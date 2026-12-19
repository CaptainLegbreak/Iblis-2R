// A compiler-made scalar deleting destructor: the class, a constructor the compiler emits its vtable from,
// and its deleting destructor, which the judge compares with the image (tools/vdtor_port.py).
#include "D2R/Allocator.h"

struct Object_141125CF0
{
    virtual ~Object_141125CF0();   // 0x0000000141125CF0
};

struct Object_141127650 : Object_141125CF0
{
    Object_141127650();
    ~Object_141127650() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_141127650::Object_141127650() {}

// 0x0000000141127650 thunk vdtor:Object_141127650
