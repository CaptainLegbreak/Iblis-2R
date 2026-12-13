typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i a, __m128i b);
extern "C" int _mm_movemask_epi8(__m128i a);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

// SSE2 string length: scans aligned 16-byte blocks for the terminator.
inline unsigned int SseStrlen_140817440(const char* szText)
{
    unsigned int nShift = (unsigned int)(unsigned long long)szText & 15;
    const __m128i* pBlock = (const __m128i*)((unsigned long long)szText & ~15ull);
    unsigned int nMask = (unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_setzero_si128(), *pBlock)) >> nShift << nShift;
    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        __m128i vZero = _mm_setzero_si128();
        do
        {
            ++pBlock;
            nMask = (unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        }
        while (nMask == 0);
        nIndex = !_BitScanForward(&nIndex, nMask) ? 32 : nIndex;
    }
    return (unsigned int)((const char*)pBlock - szText) + nIndex;
}

struct Writer_140817440;

struct Writer_140817440_VTable
{
    void* unk0x00[0x48 / 8];
    void (*Write)(Writer_140817440* pThis, const char* pText, int nLength);   // 0x48
};

struct Writer_140817440
{
    Writer_140817440_VTable* vtbl;          // 0x00
};

// Writes a C string to the writer; a null string writes nothing.
// 0x0000000140817440
void sub_0000000140817440(const char* szText, Writer_140817440* pWriter)
{
    if (szText)
    {
        void (*pfnWrite)(Writer_140817440*, const char*, int) = pWriter->vtbl->Write;
        pfnWrite(pWriter, szText, (int)SseStrlen_140817440(szText));
    }
}
