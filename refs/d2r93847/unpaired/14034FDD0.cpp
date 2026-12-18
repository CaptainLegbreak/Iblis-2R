// Bit 30 of the flags at +0x124, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014034FDD0_Object
{
    char _unk0x000[0x124];
    unsigned int dwFlags124;                     // +0x124
};

// 0x000000014034FDD0
unsigned int sub_000000014034FDD0(sub_000000014034FDD0_Object* pObject)
{
#line 63 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pObject);
    if (!pObject)
        return 0;
    return (pObject->dwFlags124 >> 30) & 1;
}
