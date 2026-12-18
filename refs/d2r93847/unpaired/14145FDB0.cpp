// The int at +0xC, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014145FDB0_Object
{
    char _unk0x00[0xC];
    int nC;                                    // +0xC
};

// 0x000000014145FDB0
int sub_000000014145FDB0(sub_000000014145FDB0_Object* pObject)
{
#line 881 "D2CMP\\src\\CelCmp.cpp"
    D2_ASSERT(pObject);
    return pObject->nC;
}
