#include "D2R/Allocator.h"

struct Object_140AE6210
{
    virtual ~Object_140AE6210();   // 0x0000000140AE6210
};

struct Object_140AF00D0 : Object_140AE6210
{
    Object_140AF00D0();
    ~Object_140AF00D0() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140AF00D0::Object_140AF00D0() {}

// 0x0000000140AF00D0 thunk vdtor:Object_140AF00D0
