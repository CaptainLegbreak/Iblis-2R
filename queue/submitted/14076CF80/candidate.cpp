extern "C" void* memcpy(void* pTarget, const void* pSource, unsigned long long nSize);
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
static IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator new: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
__forceinline void* Allocate(unsigned long long nSize)
{
    IAllocator* pAllocator = GetAllocator();
    if (nSize == 0)
        nSize = 1;
    void* p = pAllocator->Alloc(nSize, 16);
    if (!p)
        return nullptr;
    return p;
}
// libwebm's Track::Info: what the file says of every kind of track.
struct Info_14076CF80
{
    long nType;                             // 0x00
    long nNumber;                           // 0x04
    unsigned long long nUid;                // 0x08
    unsigned long long nDefaultDuration;    // 0x10
    unsigned long long nCodecDelay;         // 0x18
    unsigned long long nSeekPreRoll;        // 0x20
    char* pName;                            // 0x28
    char* pLanguage;                        // 0x30
    char* pCodecId;                         // 0x38
    char* pCodecName;                       // 0x40
    unsigned char* pCodecPrivate;           // 0x48
    unsigned long long nCodecPrivateSize;   // 0x50
    bool bLacing;                           // 0x58
    struct { long long nStart; long long nSize; } tSettings;    // 0x60

    __forceinline Info_14076CF80()
        : nUid(0), nDefaultDuration(0), nCodecDelay(0), nSeekPreRoll(0), pName(nullptr), pLanguage(nullptr), pCodecId(nullptr),
          pCodecName(nullptr), pCodecPrivate(nullptr), nCodecPrivateSize(0), bLacing(false)
    {
    }
    int CopyText(char* Info_14076CF80::*pMember, Info_14076CF80& tTarget) const;   // 0x000000014076CEC0
    int Copy(Info_14076CF80& tTarget) const;
};
// libwebm's SafeArrayAlloc: answers nothing for no or for too many elements.
__forceinline unsigned char* SafeArrayAlloc(unsigned long long nCount, unsigned long long nElementSize)
{
    if (nCount == 0 || nElementSize == 0)
        return nullptr;
    const unsigned long long nBytes = nCount * nElementSize;
    if (nBytes > 0x80000000ULL)
        return nullptr;
    return static_cast<unsigned char*>(Allocate(nBytes));
}
// Copies a track's description to another one, which must have no texts and no codec data yet.
// 0x000000014076CF80
int Info_14076CF80::Copy(Info_14076CF80& tTarget) const
{
    if (&tTarget == this)
        return 0;
    tTarget.nType = nType;
    tTarget.nNumber = nNumber;
    tTarget.nDefaultDuration = nDefaultDuration;
    tTarget.nCodecDelay = nCodecDelay;
    tTarget.nSeekPreRoll = nSeekPreRoll;
    tTarget.nUid = nUid;
    tTarget.bLacing = bLacing;
    tTarget.tSettings = tSettings;
    if (const int nStatus = CopyText(&Info_14076CF80::pName, tTarget))
        return nStatus;
    if (const int nStatus = CopyText(&Info_14076CF80::pLanguage, tTarget))
        return nStatus;
    if (const int nStatus = CopyText(&Info_14076CF80::pCodecId, tTarget))
        return nStatus;
    if (const int nStatus = CopyText(&Info_14076CF80::pCodecName, tTarget))
        return nStatus;
    if (nCodecPrivateSize > 0)
    {
        if (!pCodecPrivate)
            return -1;
        if (tTarget.pCodecPrivate)
            return -1;
        if (tTarget.nCodecPrivateSize != 0)
            return -1;
        tTarget.pCodecPrivate = SafeArrayAlloc(1, nCodecPrivateSize);
        if (!tTarget.pCodecPrivate)
            return -1;
        memcpy(tTarget.pCodecPrivate, pCodecPrivate, static_cast<unsigned long long>(nCodecPrivateSize));
        tTarget.nCodecPrivateSize = nCodecPrivateSize;
    }
    return 0;
}
