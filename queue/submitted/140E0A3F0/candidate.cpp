typedef void* (*Fn_140E34DA0)(void* pC, void* pA, void* pB);
extern Fn_140E34DA0 g_0000000141999868;   // 0x0000000141999868
void sub_0000000140E0A480(void* pFirst, void* pSecond);   // 0x0000000140E0A480

struct Source_140E0A3F0;
void sub_0000000140E29EA0(Source_140E0A3F0* pSource, void* pBuffer);   // 0x0000000140E29EA0
void sub_0000000140E34CC0(void* pFirst, void* pSecond, void* pA, void* pB);   // 0x0000000140E34CC0
void sub_0000000140E34C00(void* pFirst, void* pA, void* pB);   // 0x0000000140E34C00

struct Source_140E0A3F0
{
    unsigned int nFlags;                    // 0x00
    char aFirst[0xC];                       // 0x04
    char aSecond[1];                        // 0x10
};

// Hands the pair to the handler that matches the source's kind: bit 2, bit 1, bit 0, or the plain fallback.
// 0x0000000140E0A3F0
void sub_0000000140E0A3F0(Source_140E0A3F0* pSource, void* pA, void* pB)
{
    unsigned int nFlags = pSource->nFlags;
    if (nFlags & 4)
    {
        char aBuffer[0x40];
        sub_0000000140E29EA0(pSource, aBuffer);
        g_0000000141999868(pB, aBuffer, pA);
    }
    else if (nFlags & 2)
        sub_0000000140E34CC0(pSource->aFirst, pSource->aSecond, pA, pB);
    else if (nFlags & 1)
        sub_0000000140E34C00(pSource->aFirst, pA, pB);
    else
        sub_0000000140E0A480(pB, pA);
}
