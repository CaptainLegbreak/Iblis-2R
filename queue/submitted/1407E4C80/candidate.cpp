typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int m128i_i32[4]; } __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i a, __m128i b);
extern "C" int _mm_movemask_epi8(__m128i a);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

extern "C" __m128i _mm_load_si128(const __m128i* pBlock);

struct String_1407E4C80
{
    char aHeader[16];
    unsigned int nLength : 30;
    unsigned int nReserved : 1;
    unsigned int bExternal : 1;
    char aPadding[12];
    union
    {
        char* pExternal;
        char aStorage[16];
    };

    char* Data()
    {
        char* p = aStorage;
        if (bExternal)
            p = pExternal;
        return p;
    }
};

inline int AlignedLength(const char* pText)
{
    if (!pText)
        return 0;
    const __m128i* pBlock = (const __m128i*)pText;
    unsigned int nMask;
    do
    {
        nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(_mm_setzero_si128(), _mm_load_si128(pBlock)));
        ++pBlock;
    } while (!nMask);
    unsigned long nIndex;
    _BitScanForward(&nIndex, nMask);
    return (int)((const char*)pBlock - pText) + nIndex - 16;
}

// 0x00000001407E4C80
void sub_00000001407E4C80_UpdateLength(String_1407E4C80** ppString)
{
    String_1407E4C80* pString = *ppString;
    if (!pString)
        return;
    int nLength = AlignedLength(pString->Data());
    char* pData = pString->Data();
    int nCount = pString->nLength - nLength;
    while (nCount > 1)
        pData[(unsigned int)(--nCount + nLength)] = 0;
    pString->nLength = nLength;
}
