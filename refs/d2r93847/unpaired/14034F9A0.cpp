// Bit 18 of the flags at +0x128, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014034F9A0_Object
{
    char _unk0x000[0x128];
    unsigned int dwFlags128;                     // +0x128
};

// 0x000000014034F9A0
unsigned int sub_000000014034F9A0(sub_000000014034F9A0_Object* pObject)
{
#line 76 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pObject);
    if (!pObject)
        return 0;
    return (pObject->dwFlags128 >> 18) & 1;
}
