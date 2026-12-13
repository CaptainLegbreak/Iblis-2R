#include "D2Assert.h"

struct FlagMask_1402E32F0
{
    unsigned short nWord;   // 0x00
    unsigned short nMask;   // 0x02
};

extern FlagMask_1402E32F0 g_00000001419EFFE0[];   // 0x00000001419EFFE0

// Sets one of 0x70 flags in a word array, using the word index and mask table.
// 0x00000001402E32F0
void sub_00000001402E32F0(unsigned short* pFlags, unsigned short nFlag)
{
    D2_ASSERT(pFlags);
    D2_ASSERT(nFlag < 0x70);
    pFlags[g_00000001419EFFE0[nFlag].nWord] |= g_00000001419EFFE0[nFlag].nMask;
}
