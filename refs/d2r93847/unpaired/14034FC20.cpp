// Bit 2 of the flags at +0x128, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_000000014034FC20_Object
{
    char _unk0x000[0x128];
    unsigned int dwFlags128;                     // +0x128
};

// 0x000000014034FC20
unsigned int sub_000000014034FC20(sub_000000014034FC20_Object* pObject)
{
#line 76 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pObject);
    if (!pObject)
        return 0;
    return (pObject->dwFlags128 >> 2) & 1;
}
