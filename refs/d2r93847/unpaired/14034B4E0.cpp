// The int at +0x30, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014034B4E0_Object
{
    char _unk0x00[0x30];
    int n30;                                    // +0x30
};

// 0x000000014034B4E0
int sub_000000014034B4E0(sub_000000014034B4E0_Object* pObject)
{
#line 812 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pObject);
    return pObject->n30;
}
