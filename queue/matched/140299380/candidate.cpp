#include "D2Assert.h"

struct FlagMask_140299380
{
    unsigned short nWord;   // 0x00
    unsigned short nMask;   // 0x02
};

extern FlagMask_140299380 g_0000000141900F70[];   // 0x0000000141900F70

// Sets one of 0x70 flags in a word array, using the word index and mask table.
// 0x0000000140299380
void sub_0000000140299380(unsigned short* pFlags, unsigned short nFlag)
{
    D2_ASSERT(pFlags);
    D2_ASSERT(nFlag < 0x70);
    pFlags[g_0000000141900F70[nFlag].nWord] |= g_0000000141900F70[nFlag].nMask;
}
