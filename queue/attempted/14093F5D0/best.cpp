// Binds a source to a texture slot: clears the size when replacing one, takes the new source's size, loads the
// resource through 0x140EE8830 and, when that works, copies the resource's format flags (dropping bit 1 unless the
// slot keeps it), takes its shared palette when it has a new one, and for the default kind of source sets its
// layer. Undoes everything (0x140933570) and fails when there is no source, it is empty or the load fails.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

__forceinline void Free_14093F5D0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

__forceinline void Release_14093F5D0(Shared_0000000140614050* p)
{
    if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
    {
        p->Destroy(0);
        Free_14093F5D0(p);
    }
}

// A counted reference to a shared object.
struct Ref_14093F5D0
{
    Shared_0000000140614050* pShared;
    void* pUnused;

    Ref_14093F5D0(Shared_0000000140614050* p) : pShared(p)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~Ref_14093F5D0()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_14093F5D0(pShared);
        }
    }
};

struct Value_14093F5D0
{
    int nValue;
};
extern Value_14093F5D0 g_0000000141EBB498;   // 0x0000000141EBB498

struct ISource_14093F5D0
{
    virtual void Slot0();
    virtual void GetKind(Value_14093F5D0* pKind);   // +0x08
    virtual void Prepare();                         // +0x10
    virtual void Slot3();
    virtual int GetSize();                          // +0x20
};

struct Info_14093F5D0
{
    char unk0x00[0x10];
    unsigned short nFormat;                 // 0x10
    char unk0x12[0x06];
    Shared_0000000140614050* pPalette;      // 0x18
};

struct Resource_14093F5D0 : Shared_0000000140614050
{
    char unk0x0C[0x18 - 0x0C];
    Info_14093F5D0* pInfo;                  // 0x18
};

struct Loader_140EE8830;
bool sub_0000000140EE8830(Loader_140EE8830* pLoader, const Ref_14093F5D0& tResource, void* pArg);   // 0x0000000140EE8830
bool sub_0000000140F0D630(ISource_14093F5D0* pSource, int nLayer);   // 0x0000000140F0D630

struct Slot_14093F5D0
{
    int nSize;                              // 0x00
    int nSourceSize;                        // 0x04
    ISource_14093F5D0* pSource;             // 0x08
    char tLoader[0x04];                     // 0x10
    int nLayer;                             // 0x14
    char unk0x18[0x34 - 0x18];
    unsigned short nFormat;                 // 0x34
    bool bKeepBit1;                         // 0x36
    char unk0x37[0x50 - 0x37];
    Shared_0000000140614050* pPalette;      // 0x50

    bool sub_000000014093F5D0(ISource_14093F5D0* pNewSource, void* pArg, Resource_14093F5D0* pResource);
};
void sub_0000000140933570(Slot_14093F5D0* pSlot);   // 0x0000000140933570

// 0x000000014093F5D0
bool Slot_14093F5D0::sub_000000014093F5D0(ISource_14093F5D0* pNewSource, void* pArg, Resource_14093F5D0* pResource)
{
    if (pSource)
        *(long long*)&nSize = 0;
    pSource = pNewSource;
    const bool bOk = pNewSource && (nSize = nSourceSize = pNewSource->GetSize()) != 0
        && (pSource->Prepare(), sub_0000000140EE8830((Loader_140EE8830*)tLoader, Ref_14093F5D0(pResource), pArg));
    if (!bOk)
    {
        sub_0000000140933570(this);
        return false;
    }
    if (!pResource->pInfo)
        return false;
    nFormat = pResource->pInfo->nFormat;
    if (!bKeepBit1)
        *(unsigned char*)&nFormat &= ~2;
    Shared_0000000140614050* pNew = pResource->pInfo->pPalette;
    if (pNew && pNew != pPalette)
    {
        _InterlockedIncrement(&pNew->nRefs);
        Shared_0000000140614050* pOld = pPalette;
        pPalette = pNew;
        Release_14093F5D0(pOld);
    }
    Value_14093F5D0 tKind;
    pSource->GetKind(&tKind);
    if (g_0000000141EBB498.nValue == tKind.nValue && pSource)
    {
        if (!sub_0000000140F0D630(pSource, nLayer))
            return false;
    }
    return true;
}
