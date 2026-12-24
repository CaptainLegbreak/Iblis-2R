// Binds a source to a texture slot: clears the size when replacing one, takes the new source's size, loads the
// resource through 0x140E64500 and, when that works, copies the resource's format flags (dropping bit 1 unless the
// slot keeps it), takes its shared palette when it has a new one, and for the default kind of source sets its
// layer. Undoes everything (0x1408C1D00) and fails when there is no source, it is empty or the load fails.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

__forceinline void Free_1408CDD60(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

__forceinline void Release_1408CDD60(Shared_00000001405A5060* p)
{
    if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
    {
        p->Destroy(0);
        Free_1408CDD60(p);
    }
}

// A counted reference to a shared object.
struct Ref_1408CDD60
{
    Shared_00000001405A5060* pShared;
    void* pUnused;

    Ref_1408CDD60(Shared_00000001405A5060* p) : pShared(p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~Ref_1408CDD60()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1408CDD60(pShared);
        }
    }
};

struct Value_1408CDD60
{
    int nValue;
};
extern Value_1408CDD60 g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct ISource_1408CDD60
{
    virtual void Slot0();
    virtual void GetKind(Value_1408CDD60* pKind);   // +0x08
    virtual void Prepare();                         // +0x10
    virtual void Slot3();
    virtual int GetSize();                          // +0x20
};

struct Info_1408CDD60
{
    char unk0x00[0x10];
    unsigned short nFormat;                 // 0x10
    char unk0x12[0x06];
    Shared_00000001405A5060* pPalette;      // 0x18
};

struct Resource_1408CDD60 : Shared_00000001405A5060
{
    char unk0x0C[0x18 - 0x0C];
    Info_1408CDD60* pInfo;                  // 0x18
};

struct Loader_140E64500;
bool sub_0000000140E64500(Loader_140E64500* pLoader, const Ref_1408CDD60& tResource, void* pArg);   // 0x0000000140E64500
bool sub_0000000140E89300(ISource_1408CDD60* pSource, int nLayer);   // 0x0000000140E89300

struct Slot_1408CDD60
{
    int nSize;                              // 0x00
    int nSourceSize;                        // 0x04
    ISource_1408CDD60* pSource;             // 0x08
    char tLoader[0x04];                     // 0x10
    int nLayer;                             // 0x14
    char unk0x18[0x34 - 0x18];
    unsigned short nFormat;                 // 0x34
    bool bKeepBit1;                         // 0x36
    char unk0x37[0x50 - 0x37];
    Shared_00000001405A5060* pPalette;      // 0x50

    bool sub_00000001408CDD60(ISource_1408CDD60* pNewSource, void* pArg, Resource_1408CDD60* pResource);
};
void sub_00000001408C1D00(Slot_1408CDD60* pSlot);   // 0x00000001408C1D00

// 0x00000001408CDD60
bool Slot_1408CDD60::sub_00000001408CDD60(ISource_1408CDD60* pNewSource, void* pArg, Resource_1408CDD60* pResource)
{
    if (pSource)
        *(long long*)&nSize = 0;
    pSource = pNewSource;
    const bool bOk = pNewSource && (nSize = nSourceSize = pNewSource->GetSize()) != 0
        && (pSource->Prepare(), sub_0000000140E64500((Loader_140E64500*)tLoader, Ref_1408CDD60(pResource), pArg));
    if (!bOk)
    {
        sub_00000001408C1D00(this);
        return false;
    }
    if (!pResource->pInfo)
        return false;
    nFormat = pResource->pInfo->nFormat;
    if (!bKeepBit1)
        *(unsigned char*)&nFormat &= ~2;
    Shared_00000001405A5060* pNew = pResource->pInfo->pPalette;
    if (pNew && pNew != pPalette)
    {
        _InterlockedIncrement(&pNew->nRefs);
        Shared_00000001405A5060* pOld = pPalette;
        pPalette = pNew;
        Release_1408CDD60(pOld);
    }
    Value_1408CDD60 tKind;
    pSource->GetKind(&tKind);
    if (g_0000000141DCC0C4.nValue == tKind.nValue && pSource)
    {
        if (!sub_0000000140E89300(pSource, nLayer))
            return false;
    }
    return true;
}
