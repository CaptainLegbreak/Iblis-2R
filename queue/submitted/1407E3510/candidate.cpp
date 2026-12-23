typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
{
    char m128i_i8[16];
    int m128i_i32[4];
    long long m128i_i64[2];
} __m128i;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128i _mm_cmpeq_epi8(__m128i vLeft, __m128i vRight);
extern "C" int _mm_movemask_epi8(__m128i vValue);
extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

// The number of characters before the null, sixteen at a time.
static inline int StringLength_1407E3510(const char* pText)
{
    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned long long nShift = (unsigned long long)pText & 15;
    __m128i vZero = _mm_setzero_si128();
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> (int)nShift) << (int)nShift;
    unsigned long nIndex;
    if (!_BitScanForward(&nIndex, nMask))
    {
        do
        {
            ++pBlock;
            nMask = _mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock));
        } while (!nMask);
        unsigned long nLast;
        if (!_BitScanForward(&nLast, nMask))
            nLast = 32;
        nIndex = nLast;
    }
    return (int)((unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}

struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
// Characters and their number.
struct StringView_1407E3410
{
    const char* pData;                      // 0x00
    int nLength;                            // 0x08

    __forceinline StringView_1407E3410(const char* sz) : pData(sz) { nLength = StringLength_1407E3510(pData); }
    __forceinline bool Empty() const { return !(pData && *pData && nLength); }
};
StringView_1407E3410 sub_00000001407E3410(int nType);   // 0x00000001407E3410

// What is known of a kind of parameter.
struct D2KindTxtStrc
{
    int nType;                              // 0x00: the number that 0x00000001407E3410 names
    int nKind;                              // 0x04
    int nBase;                              // 0x08: 0 or -1 for none
    int nFlags;                             // 0x0C: bit 0 says that it's a sampler
    const char* szShort;                    // 0x10
};
extern const D2KindTxtStrc g_000000014165AE20[];   // 0x000000014165AE20

// A counted text.
struct Ref_1407E32A0
{
    Shared_0000000140614050* p;             // 0x00

    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
    __forceinline void Append(const StringView_1407E3410& t) { sub_00000001407E5090(t.pData, t.nLength); }
    __forceinline void AppendAny(const StringView_1407E3410& t)
    {
        if (!t.Empty())
            Append(t);
    }
    Ref_1407E32A0(const Ref_1407E32A0& t);
    ~Ref_1407E32A0();
};
struct Text_1407E32A0
{
    Shared_0000000140614050* p;             // 0x00

    Ref_1407E32A0 sub_00000001407E32A0() const;   // 0x00000001407E32A0
};
struct Param_1407E3510
{
    void* p00;                              // 0x00
    int nKind;                              // 0x08: 0 for none
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
};
struct Shader_1407E3510
{
    Text_1407E32A0 tName;                   // 0x00
    int n08;                                // 0x08
    int nFlags;                             // 0x0C
    void* p10;                              // 0x10
    Param_1407E3510* pParams;               // 0x18
    unsigned int nParams;                   // 0x20

    Ref_1407E32A0 sub_00000001407E3510() const;
};

// The name of a shader with its parameters and the contexts that it uses.
// 0x00000001407E3510
Ref_1407E32A0 Shader_1407E3510::sub_00000001407E3510() const
{
    Ref_1407E32A0 tWhole = tName.sub_00000001407E32A0();
    const Param_1407E3510* pEnd = pParams + nParams;
    for (const Param_1407E3510* p = pParams; p != pEnd; ++p)
    {
        if (p->nKind != 0)
        {
            tWhole.Append(StringView_1407E3410("_"));
            const D2KindTxtStrc& t = g_000000014165AE20[p->nKind];
            if (t.nBase != 0 && t.nBase != -1)
            {
                if (t.szShort && *t.szShort)
                    tWhole.Append(StringView_1407E3410(t.szShort));
            }
            else if (t.nFlags & 1)
            {
                tWhole.AppendAny(sub_00000001407E3410(t.nType));
            }
        }
    }
    if (nFlags & 1)
        tWhole.Append(StringView_1407E3410("_SceneCtx"));
    if (nFlags & 2)
        tWhole.Append(StringView_1407E3410("_pCtxI"));
    if (nFlags & 4)
        tWhole.Append(StringView_1407E3410("_RandCtx"));
    if (nFlags & 8)
        tWhole.Append(StringView_1407E3410("_pCtxS"));
    if (nFlags & 16)
        tWhole.Append(StringView_1407E3410("_int"));
    return tWhole;
}
