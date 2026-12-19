#include "D2R/Allocator.h"

struct Object_140B60170
{
    virtual ~Object_140B60170();   // 0x0000000140B60170
};

struct Object_140B6A040 : Object_140B60170
{
    Object_140B6A040();
    ~Object_140B6A040() override {}
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140B6A040::Object_140B6A040() {}

// 0x0000000140B6A040 thunk vdtor:Object_140B6A040
