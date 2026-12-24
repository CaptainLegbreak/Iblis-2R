extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CC6B8[];   // 0x00000001416CC6B8

// The source object that the new one copies three settings from.
struct Source_140F45530
{
    void* pVtbl;                            // 0x00
    volatile long nRefs;                    // 0x08
    char pad0C[0x1B4 - 0x0C];
    int nSetting;                           // 0x1B4
    char pad1B8[0x214 - 0x1B8];
    unsigned char nFlagB;                   // 0x214
    unsigned char nFlagA;                   // 0x215
};

struct Object_140F45530;
struct VTable_140F45530
{
    void (*pfDestroy)(Object_140F45530* pThis, int nFlags);
};

// A reference-counted 0x50-byte object that points at itself, an owner and a source object.
struct Object_140F45530
{
    const VTable_140F45530* pVtbl;          // 0x00
    volatile long nRefs;                    // 0x08
    volatile long nWeaks;                   // 0x0C
    Object_140F45530* pSelf;                // 0x10
    void* pOwner;                           // 0x18
    Source_140F45530* pSource;              // 0x20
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

struct Ref_140F45530
{
    Object_140F45530* p;
};

// Makes the object for an owner and a source, copies the source's settings into it, and returns a reference to it.
// 0x0000000140F45530
Ref_140F45530* sub_0000000140F45530(Ref_140F45530* pResult, void* pOwner, Source_140F45530* pSource, int nKind, int nExtra)
{
    Object_140F45530* pObject;
    if (g_0000000141CF8060)
        pObject = (Object_140F45530*)g_0000000141CF8060(0x50, 8, 0);
    else
        pObject = (Object_140F45530*)sub_0000000140771E50(0x50, 8, 0);
    if (!pObject)
    {
        pResult->p = nullptr;
        return pResult;
    }
    pObject->nRefs = 0;
    pObject->nWeaks = 0;
    pObject->pVtbl = (const VTable_140F45530*)g_00000001416CF058;
    pObject->pSelf = pObject;
    pObject->pOwner = pOwner;
    pObject->pSource = pSource;
    if (pSource)
        _InterlockedIncrement(&pSource->nRefs);
    pObject->nKind = nKind;
    pObject->nExtra = nExtra;
    pObject->pVtbl = (const VTable_140F45530*)g_00000001416CC6B8;
    pObject->p30 = nullptr;
    pObject->nSetting = 0;
    *(unsigned short*)&pObject->nFlagA = 0;
    pObject->p40 = nullptr;
    pObject->p48 = nullptr;
    _InterlockedIncrement(&pObject->nRefs);
    if (Source_140F45530* p = pObject->pSource)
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
        if (g_0000000141CF8068)
            g_0000000141CF8068(pObject, 0);
        else
            sub_0000000140771F10(pObject, 0);
    }
    return pResult;
}
