// The int at +0x14, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001402F6DA0_Object
{
    char _unk0x00[0x14];
    int n14;                                    // +0x14
};

// 0x00000001402F6DA0
int sub_00000001402F6DA0(sub_00000001402F6DA0_Object* pObject)
{
#line 4120 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pObject);
    return pObject->n14;
}
