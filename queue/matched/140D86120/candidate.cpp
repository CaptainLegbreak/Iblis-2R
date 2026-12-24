typedef void* (*Fn_140DB0AD0)(void* pC, void* pA, void* pB);
extern Fn_140DB0AD0 g_00000001418AA4E8;   // 0x00000001418AA4E8
void sub_0000000140D861B0(void* pFirst, void* pSecond);   // 0x0000000140D861B0

struct Source_140D86120;
void sub_0000000140DA5BD0(Source_140D86120* pSource, void* pBuffer);   // 0x0000000140DA5BD0
void sub_0000000140DB09F0(void* pFirst, void* pSecond, void* pA, void* pB);   // 0x0000000140DB09F0
void sub_0000000140DB0930(void* pFirst, void* pA, void* pB);   // 0x0000000140DB0930

struct Source_140D86120
{
    unsigned int nFlags;                    // 0x00
    char aFirst[0xC];                       // 0x04
    char aSecond[1];                        // 0x10
};

// Hands the pair to the handler that matches the source's kind: bit 2, bit 1, bit 0, or the plain fallback.
// 0x0000000140D86120
void sub_0000000140D86120(Source_140D86120* pSource, void* pA, void* pB)
{
    unsigned int nFlags = pSource->nFlags;
    if (nFlags & 4)
    {
        char aBuffer[0x40];
        sub_0000000140DA5BD0(pSource, aBuffer);
        g_00000001418AA4E8(pB, aBuffer, pA);
    }
    else if (nFlags & 2)
        sub_0000000140DB09F0(pSource->aFirst, pSource->aSecond, pA, pB);
    else if (nFlags & 1)
        sub_0000000140DB0930(pSource->aFirst, pA, pB);
    else
        sub_0000000140D861B0(pB, pA);
}
