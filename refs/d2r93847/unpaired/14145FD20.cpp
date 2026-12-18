// The address of the object's member at +0x18, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014145FD20_Object
{
    char _unk0x00[0x18];
    char a18[1];                                     // +0x18
};

// 0x000000014145FD20
char* sub_000000014145FD20(sub_000000014145FD20_Object* pObject)
{
#line 968 "D2CMP\\src\\CelCmp.cpp"
    D2_ASSERT(pObject);
    return pObject->a18;
}
