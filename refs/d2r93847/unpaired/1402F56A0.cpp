// The int at +0x28, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001402F56A0_Object
{
    char _unk0x00[0x28];
    int n28;                                    // +0x28
};

// 0x00000001402F56A0
int sub_00000001402F56A0(sub_00000001402F56A0_Object* pObject)
{
#line 3717 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pObject);
    return pObject->n28;
}
