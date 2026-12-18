// Bit 17 of the flags at +0x124, asserting the object. Written from the disassembly.
#include "D2Assert.h"

struct sub_0000000140350160_Object
{
    char _unk0x000[0x124];
    unsigned int dwFlags124;                     // +0x124
};

// 0x0000000140350160
unsigned int sub_0000000140350160(sub_0000000140350160_Object* pObject)
{
#line 63 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pObject);
    if (!pObject)
        return 0;
    return (pObject->dwFlags124 >> 17) & 1;
}
