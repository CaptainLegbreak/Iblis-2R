// The int at +0x10, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001402F6DE0_Object
{
    char _unk0x00[0x10];
    int n10;                                    // +0x10
};

// 0x00000001402F6DE0
int sub_00000001402F6DE0(sub_00000001402F6DE0_Object* pObject)
{
#line 4113 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pObject);
    return pObject->n10;
}
