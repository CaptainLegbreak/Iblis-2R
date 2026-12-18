// The int at +0x2C, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_00000001402F56E0_Object
{
    char _unk0x00[0x2C];
    int n2C;                                    // +0x2C
};

// 0x00000001402F56E0
int sub_00000001402F56E0(sub_00000001402F56E0_Object* pObject)
{
#line 3736 "D2Common\\src\\Stats\\Stats.cpp"
    D2_ASSERT(pObject);
    return pObject->n2C;
}
