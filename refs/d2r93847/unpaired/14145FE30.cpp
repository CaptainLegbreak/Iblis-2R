// The int at +0x4, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014145FE30_Object
{
    char _unk0x00[0x4];
    int n4;                                    // +0x4
};

// 0x000000014145FE30
int sub_000000014145FE30(sub_000000014145FE30_Object* pObject)
{
#line 851 "D2CMP\\src\\CelCmp.cpp"
    D2_ASSERT(pObject);
    return pObject->n4;
}
