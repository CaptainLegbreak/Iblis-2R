extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417B9C90[];   // 0x00000001417B9C90

// The source object that the new one copies three settings from.
struct Source_140FC9800
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    char pad0C[0x1B4 - 0x0C];
    int nSetting;                           // 0x1B4
    char pad1B8[0x214 - 0x1B8];
    unsigned char nFlagB;                   // 0x214
    unsigned char nFlagA;                   // 0x215
};

struct Object_140FC9800;
struct VTable_140FC9800
{
    void (*pfDestroy)(Object_140FC9800* pThis, int nFlags);
};

// A reference-counted 0x50-byte object that points at itself, an owner and a source object.
struct Object_140FC9800
{
    const VTable_140FC9800* pVtbl;          // 0x00
    volatile long nRefs;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Object_140FC9800* pSelf;                // 0x10
    void* pOwner;                           // 0x18
    Source_140FC9800* pSource;              // 0x20
    int nKind;                              // 0x28
    int nExtra;                             // 0x2C
    void* p30;                              // 0x30
    int nSetting;                           // 0x38
    unsigned char nFlagA;                   // 0x3C
    unsigned char nFlagB;                   // 0x3D
    char pad3E[2];
    void* p40;                              // 0x40
    void* p48;                              // 0x48
};

struct Ref_140FC9800
{
    Object_140FC9800* p;
};

// Makes the object for an owner and a source, copies the source's settings into it, and returns a reference to it.
// 0x0000000140FC9800
Ref_140FC9800* sub_0000000140FC9800(Ref_140FC9800* pResult, void* pOwner, Source_140FC9800* pSource, int nKind, int nExtra)
{
    Object_140FC9800* pObject;
    if (g_0000000141DE7268)
        pObject = (Object_140FC9800*)g_0000000141DE7268(0x50, 8, 0);
    else
        pObject = (Object_140FC9800*)sub_00000001407E2F70(0x50, 8, 0);
    if (!pObject)
    {
        pResult->p = nullptr;
        return pResult;
    }
    pObject->nRefs = 0;
    pObject->nWeaks = 0;
    pObject->pVtbl = (const VTable_140FC9800*)g_00000001417BC638;
    pObject->pSelf = pObject;
    pObject->pOwner = pOwner;
    pObject->pSource = pSource;
    if (pSource)
        _InterlockedIncrement(&pSource->nRefs);
    pObject->nKind = nKind;
    pObject->nExtra = nExtra;
    pObject->pVtbl = (const VTable_140FC9800*)g_00000001417B9C90;
    pObject->p30 = nullptr;
    pObject->nSetting = 0;
    *(unsigned short*)&pObject->nFlagA = 0;
    pObject->p40 = nullptr;
    pObject->p48 = nullptr;
    _InterlockedIncrement(&pObject->nRefs);
    if (Source_140FC9800* p = pObject->pSource)
    {
        pObject->nSetting = p->nSetting;
        pObject->nFlagA = p->nFlagA;
        pObject->nFlagB = p->nFlagB;
    }
    pResult->p = pObject;
    _InterlockedIncrement(&pObject->nRefs);
    if (_InterlockedExchangeAdd(&pObject->nRefs, -1) == 1)
    {
        pObject->pVtbl->pfDestroy(pObject, 0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pObject, 0);
        else
            sub_00000001407E3030(pObject, 0);
    }
    return pResult;
}
