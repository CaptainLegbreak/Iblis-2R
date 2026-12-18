// The int at +0x8, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014145FD70_Object
{
    char _unk0x00[0x8];
    int n8;                                    // +0x8
};

// 0x000000014145FD70
int sub_000000014145FD70(sub_000000014145FD70_Object* pObject)
{
#line 866 "D2CMP\\src\\CelCmp.cpp"
    D2_ASSERT(pObject);
    return pObject->n8;
}
