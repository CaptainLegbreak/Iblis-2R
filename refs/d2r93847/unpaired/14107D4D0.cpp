// Prism streaming engine: stores the owner and two settings, asserting the level is at most 3. Written from the
// disassembly.
#include "D2Assert.h"

struct sub_000000014107D4D0_Object
{
    char _unk0x00[0x8];
    void* pOwner;                                    // +0x08
    char _unk0x10[0x4C];
    unsigned int nLevel;                             // +0x5C
    int nValue;                                      // +0x60
};

// 0x000000014107D4D0
void sub_000000014107D4D0(sub_000000014107D4D0_Object* pObject, void* pOwner, int nValue, unsigned int nLevel)
{
    pObject->pOwner = pOwner;
    pObject->nValue = nValue;
    pObject->nLevel = nLevel;
#line 40 "package_cache\\prism\\2afda49\\runtime\\src\\util\\streaming_engine.cpp"
    D2_ASSERT(nLevel <= 3);
}
