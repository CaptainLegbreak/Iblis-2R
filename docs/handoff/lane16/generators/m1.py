import itertools
SL='''typedef union __declspec(intrin_type) __declspec(align(16)) __m128i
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
@F@ int StringLength_1407E3510(const char* pText)
{
@N@    const __m128i* pBlock = (const __m128i*)((unsigned long long)pText & ~15ull);
    unsigned int nShift = (unsigned int)(unsigned long long)pText & 15;
    __m128i vZero = _mm_setzero_si128();
    unsigned int nMask = ((unsigned int)_mm_movemask_epi8(_mm_cmpeq_epi8(vZero, *pBlock)) >> nShift) << nShift;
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
    return (int)((unsigned int)(unsigned long long)pBlock - (unsigned int)(unsigned long long)pText) + nIndex;
}
'''
SRC='''
struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
struct StringView_1407E3410
{
    const char* pData;                      // 0x00
    int nLength;                            // 0x08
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
    __forceinline void Append(const char* szPath) { @A1@ }
    __forceinline void Append(const StringView_1407E3410& t) { @A2@ }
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
@LOOP@
    {
        if (p->nKind != 0)
        {
            tWhole.Append("_");
            const D2KindTxtStrc@K@ g_000000014165AE20[p->nKind];
            if (@C@)
            {
                @S1@
            }
            else if (@R@nFlags & 1)
            {
                @S2@
            }
        }
    }
    if (nFlags & 1)
        tWhole.Append("_SceneCtx");
    if (nFlags & 2)
        tWhole.Append("_pCtxI");
    if (nFlags & 4)
        tWhole.Append("_RandCtx");
    if (nFlags & 8)
        tWhole.Append("_pCtxS");
    if (nFlags & 16)
        tWhole.Append("_int");
    return tWhole;
}
'''
def gen():
    for f,n,a1,k,c,s1,s2,l in itertools.product(('static inline','__forceinline'),('','    if (!pText)\n        return 0;\n'),
      ('sub_00000001407E5090(szPath, StringLength_1407E3510(szPath));',),
      ('& t =','* t = &'),('T.nBase != 0 && T.nBase != -1','(unsigned int)(T.nBase + 1) > 1'),
      ('const char* szShort = T.szShort;\n                if (szShort && *szShort)\n                    tWhole.Append(szShort);','if (T.szShort && *T.szShort)\n                    tWhole.Append(T.szShort);'),
      ('const StringView_1407E3410 v = sub_00000001407E3410(T.nType);\n                if (v.pData && *v.pData && v.nLength)\n                    tWhole.sub_00000001407E5090(v.pData, v.nLength);',
       'const StringView_1407E3410& v = sub_00000001407E3410(T.nType);\n                if (v.pData && *v.pData && v.nLength)\n                    tWhole.sub_00000001407E5090(v.pData, v.nLength);',
       'tWhole.Append(sub_00000001407E3410(T.nType));'),
      ('    const Param_1407E3510* pEnd = pParams + nParams;\n    for (const Param_1407E3510* p = pParams; p != pEnd; ++p)','    const Param_1407E3510* p = pParams;\n    for (const Param_1407E3510* pEnd = p + nParams; p != pEnd; ++p)')):
        t='t.' if k[0]=='&' else 't->'
        s=SL.replace('@F@',f).replace('@N@',n)+SRC.replace('@A1@',a1).replace('@A2@','if (t.pData && *t.pData && t.nLength)\n            sub_00000001407E5090(t.pData, t.nLength);').replace('@K@',k).replace('@C@',c).replace('@S1@',s1).replace('@S2@',s2).replace('@R@',t).replace('@LOOP@',l).replace('T.',t)
        s=s.replace('= &g_','= &g_').replace('= & g_','= &g_')
        yield '|'.join(str(x)[:18].replace('\n',' ') for x in (f,n,k,c,s1,s2,l)),s
