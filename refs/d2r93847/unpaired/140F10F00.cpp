// Forwarder: calls 0x14007C080 with the first pair's two fields, 0, and the second pair's two fields. Written from
// the disassembly.

struct sub_0000000140F10F00_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

void sub_000000014007C080(void* pFirst, void* pSecond, int nFlags, void* pSecondAgain, void* pThird, void* pFourth);   // 0x000000014007C080

// 0x0000000140F10F00
void sub_0000000140F10F00(const sub_0000000140F10F00_Pair* pTarget, const sub_0000000140F10F00_Pair* pSource)
{
    sub_000000014007C080(pTarget->pFirst, pTarget->pSecond, 0, pTarget->pSecond, pSource->pFirst, pSource->pSecond);
}
