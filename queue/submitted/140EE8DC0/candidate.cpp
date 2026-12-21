typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)

extern const char g_00000001417AE668[];   // 0x00000001417AE668
extern const char g_00000001417AE6F0[];   // 0x00000001417AE6F0
extern const char g_00000001417AE778[];   // 0x00000001417AE778
extern const char g_00000001417AE800[];   // 0x00000001417AE800
extern const char g_00000001417AE910[];   // 0x00000001417AE910
extern const char g_00000001417AE998[];   // 0x00000001417AE998

// A small codec object: its vtable picks the kind, then a mode and two sizes.
struct Codec_140EE8DC0
{
    const void* pVtbl;                      // 0x00
    int nMode;                              // 0x08
    int nSizeA;                             // 0x0C
    int nSizeB;                             // 0x10
};

static __forceinline Codec_140EE8DC0* Alloc_140EE8DC0()
{
    if (g_0000000141DE7268)
        return (Codec_140EE8DC0*)g_0000000141DE7268(0x18, 8, 0);
    return (Codec_140EE8DC0*)sub_00000001407E2F70(0x18, 8, 0);
}

static __forceinline void Make_140EE8DC0(Codec_140EE8DC0*& pResult, const char* pVtbl, int nMode, int nSizeA, int nSizeB, bool bSizeAFirst)
{
    Codec_140EE8DC0* pCodec = Alloc_140EE8DC0();
    if (pCodec)
    {
        pCodec->nMode = nMode;
        pCodec->pVtbl = pVtbl;
        pResult = pCodec;
        if (bSizeAFirst)
        {
            pCodec->nSizeA = nSizeA;
            pCodec->nSizeB = nSizeB;
        }
        else
        {
            pCodec->nSizeB = nSizeB;
            pCodec->nSizeA = nSizeA;
        }
    }
}

// Makes one of six codec objects by kind; null for an unknown kind or when the allocation fails.
// 0x0000000140EE8DC0
Codec_140EE8DC0* sub_0000000140EE8DC0(int nKind)
{
    Codec_140EE8DC0* pCodec = nullptr;
    switch (nKind)
    {
    case 0: Make_140EE8DC0(pCodec, g_00000001417AE668, 0, 4, 6, false); break;
    case 1: Make_140EE8DC0(pCodec, g_00000001417AE6F0, 0, 4, 6, false); break;
    case 2: Make_140EE8DC0(pCodec, g_00000001417AE910, 1, 4, 6, false); break;
    case 3: Make_140EE8DC0(pCodec, g_00000001417AE998, 1, 4, 6, false); break;
    case 4:
    {
        Codec_140EE8DC0* pNew = Alloc_140EE8DC0();
        if (pNew)
        {
            pNew->pVtbl = g_00000001417AE800;
            pNew->nMode = 1;
            pCodec = pNew;
            pNew->nSizeA = 6;
            pNew->nSizeB = 12;
        }
        break;
    }
    case 5: Make_140EE8DC0(pCodec, g_00000001417AE778, 2, 4, 6, false); break;
    }
    return pCodec;
}
