// The int at +0x18, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001402F6D60_Object
{
    char _unk0x00[0x18];
    int n18;                                    // +0x18
};

// 0x00000001402F6D60
int sub_00000001402F6D60(sub_00000001402F6D60_Object* pObject)
{
#line 4127 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pObject);
    return pObject->n18;
}
