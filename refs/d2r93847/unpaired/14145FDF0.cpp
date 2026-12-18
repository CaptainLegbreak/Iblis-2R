// The int at +0x10, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014145FDF0_Object
{
    char _unk0x00[0x10];
    int n10;                                    // +0x10
};

// 0x000000014145FDF0
int sub_000000014145FDF0(sub_000000014145FDF0_Object* pObject)
{
#line 896 "D2CMP\\src\\CelCmp.cpp"
    D2_ASSERT(pObject);
    return pObject->n10;
}
