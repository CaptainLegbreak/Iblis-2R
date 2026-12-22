// Complete QuestRecord.cpp44 ResetIntermediateStateFlags + Fog BitManip144 ClearBitState.
#include "D2Assert.h"
struct D2BitBufferStrc
{
    unsigned char* pBuffer;
};
const unsigned masks[32] = {0xfffffffe, 0xfffffffd, 0xfffffffb, 0xfffffff7, 0xffffffef, 0xffffffdf, 0xffffffbf, 0xffffff7f, 0xfffffeff, 0xfffffdff, 0xfffffbff, 0xfffff7ff, 0xffffefff, 0xffffdfff, 0xffffbfff, 0xffff7fff, 0xfffeffff, 0xfffdffff, 0xfffbffff, 0xfff7ffff, 0xffefffff, 0xffdfffff, 0xffbfffff, 0xff7fffff, 0xfeffffff, 0xfdffffff, 0xfbffffff, 0xf7ffffff, 0xefffffff, 0xdfffffff, 0xbfffffff, 0x7fffffff}; // 0x000000014165AC60
inline void Clear(unsigned char* bits, long long bit)
{
    bits[bit >> 3] &= masks[bit & 7];
}
// Actual modern pointer-sized signed bit addressing; quest*16 remains source int arithmetic.
// 0x00000001402CA880
void sub_00000001402CA880(D2BitBufferStrc* f, int quest)
{
    D2_ASSERT(f);
    for (int i = 2; i <= 11; ++i)
        { auto t_927 = f->pBuffer; Clear(t_927, static_cast<long long>(16 * quest) + i); }
}
