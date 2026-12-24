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
static inline int StringLength_1407723F0(const char* pText)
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

struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
// Characters and their number.
struct StringView_1407722F0
{
    const char* pData;                      // 0x00
    int nLength;                            // 0x08

    __forceinline StringView_1407722F0(const char* sz) : pData(sz) { nLength = StringLength_1407723F0(pData); }
    __forceinline bool Empty() const { return !(pData && *pData && nLength); }
};
StringView_1407722F0 sub_00000001407722F0(int nType);   // 0x00000001407722F0

// What is known of a kind of parameter.
struct D2KindTxtStrc
{
    int nType;                              // 0x00: the number that 0x00000001407722F0 names
    int nKind;                              // 0x04
    int nBase;                              // 0x08: 0 or -1 for none
    int nFlags;                             // 0x0C: bit 0 says that it's a sampler
    const char* szShort;                    // 0x10
};
extern const D2KindTxtStrc g_0000000141579080[];   // 0x0000000141579080

// A counted text.
struct Ref_140772180
{
    Shared_00000001405A5060* p;             // 0x00

    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
    __forceinline void Append(const StringView_1407722F0& t) { sub_0000000140773F70(t.pData, t.nLength); }
    __forceinline void AppendAny(const StringView_1407722F0& t)
    {
        if (!t.Empty())
            Append(t);
    }
    Ref_140772180(const Ref_140772180& t);
    ~Ref_140772180();
};
struct Text_140772180
{
    Shared_00000001405A5060* p;             // 0x00

    Ref_140772180 sub_0000000140772180() const;   // 0x0000000140772180
};
struct Param_1407723F0
{
    void* p00;                              // 0x00
    int nKind;                              // 0x08: 0 for none
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
};
struct Shader_1407723F0
{
    Text_140772180 tName;                   // 0x00
    int n08;                                // 0x08
    int nFlags;                             // 0x0C
    void* p10;                              // 0x10
    Param_1407723F0* pParams;               // 0x18
    unsigned int nParams;                   // 0x20

    Ref_140772180 sub_00000001407723F0() const;
};

// The name of a shader with its parameters and the contexts that it uses.
// 0x00000001407723F0
Ref_140772180 Shader_1407723F0::sub_00000001407723F0() const
{
    Ref_140772180 tWhole = tName.sub_0000000140772180();
    const Param_1407723F0* pEnd = pParams + nParams;
    for (const Param_1407723F0* p = pParams; p != pEnd; ++p)
    {
        if (p->nKind != 0)
        {
            tWhole.Append(StringView_1407722F0("_"));
            const D2KindTxtStrc& t = g_0000000141579080[p->nKind];
            if (t.nBase != 0 && t.nBase != -1)
            {
                if (t.szShort && *t.szShort)
                    tWhole.Append(StringView_1407722F0(t.szShort));
            }
            else if (t.nFlags & 1)
            {
                tWhole.AppendAny(sub_00000001407722F0(t.nType));
            }
        }
    }
    if (nFlags & 1)
        tWhole.Append(StringView_1407722F0("_SceneCtx"));
    if (nFlags & 2)
        tWhole.Append(StringView_1407722F0("_pCtxI"));
    if (nFlags & 4)
        tWhole.Append(StringView_1407722F0("_RandCtx"));
    if (nFlags & 8)
        tWhole.Append(StringView_1407722F0("_pCtxS"));
    if (nFlags & 16)
        tWhole.Append(StringView_1407722F0("_int"));
    return tWhole;
}
