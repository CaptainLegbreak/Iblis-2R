typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)

extern const char g_00000001416C1070[];   // 0x00000001416C1070
extern const char g_00000001416C1318[];   // 0x00000001416C1318
extern const char g_00000001416C1290[];   // 0x00000001416C1290
extern const char g_00000001416C1208[];   // 0x00000001416C1208
extern const char g_00000001416C10F8[];   // 0x00000001416C10F8
extern const char g_00000001416C13A0[];   // 0x00000001416C13A0

// A small codec object: its vtable picks the kind, then a mode and two sizes.
struct Codec_140E64A90
{
    const void* pVtbl;                      // 0x00
    int nMode;                              // 0x08
    int nSizeA;                             // 0x0C
    int nSizeB;                             // 0x10
};

static __forceinline Codec_140E64A90* Alloc_140E64A90()
{
    if (g_0000000141CF8060)
        return (Codec_140E64A90*)g_0000000141CF8060(0x18, 8, 0);
    return (Codec_140E64A90*)sub_0000000140771E50(0x18, 8, 0);
}

static __forceinline void Make_140E64A90(Codec_140E64A90*& pResult, const char* pVtbl, int nMode, int nSizeA, int nSizeB, bool bSizeAFirst)
{
    Codec_140E64A90* pCodec = Alloc_140E64A90();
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
// 0x0000000140E64A90
Codec_140E64A90* sub_0000000140E64A90(int nKind)
{
    Codec_140E64A90* pCodec = nullptr;
    switch (nKind)
    {
    case 0: Make_140E64A90(pCodec, g_00000001416C1070, 0, 4, 6, false); break;
    case 1: Make_140E64A90(pCodec, g_00000001416C1318, 0, 4, 6, false); break;
    case 2: Make_140E64A90(pCodec, g_00000001416C10F8, 1, 4, 6, false); break;
    case 3: Make_140E64A90(pCodec, g_00000001416C13A0, 1, 4, 6, false); break;
    case 4:
    {
        Codec_140E64A90* pNew = Alloc_140E64A90();
        if (pNew)
        {
            pNew->pVtbl = g_00000001416C1208;
            pNew->nMode = 1;
            pCodec = pNew;
            pNew->nSizeA = 6;
            pNew->nSizeB = 12;
        }
        break;
    }
    case 5: Make_140E64A90(pCodec, g_00000001416C1290, 2, 4, 6, false); break;
    }
    return pCodec;
}
