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
struct Info_14076CEC0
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
    long long nSettingsStart;               // 0x60
    long long nSettingsSize;                // 0x68

    __forceinline Info_14076CEC0()
        : nUid(0), nDefaultDuration(0), nCodecDelay(0), nSeekPreRoll(0), pName(nullptr), pLanguage(nullptr), pCodecId(nullptr),
          pCodecName(nullptr), pCodecPrivate(nullptr), nCodecPrivateSize(0), bLacing(false)
    {
    }
    int CopyText(char* Info_14076CEC0::*pMember, Info_14076CEC0& tTarget) const;
};
extern "C" unsigned long long strlen(const char* pText);
#pragma intrinsic(strlen)
extern "C" char* strcpy(char* pTarget, const char* pSource);
#pragma intrinsic(strcpy)

// libwebm's SafeArrayAlloc: answers nothing for no or for too many elements.
__forceinline char* SafeArrayAlloc(unsigned long long nCount, unsigned long long nElementSize)
{
    if (nCount == 0 || nElementSize == 0)
        return nullptr;
    const unsigned long long nBytes = nCount * nElementSize;
    if (nBytes > 0x80000000ULL)
        return nullptr;
    return static_cast<char*>(Allocate(nBytes));

}
// Copies one of a track's texts to another description. It must have none yet.
// 0x000000014076CEC0
int Info_14076CEC0::CopyText(char* Info_14076CEC0::*pMember, Info_14076CEC0& tTarget) const
{
    char*& pTo = tTarget.*pMember;
    if (pTo)
        return -1;
    const char* const pFrom = this->*pMember;
    if (pFrom == nullptr)
        return 0;

    long long nBytes = strlen(pFrom);
    nBytes++;
    pTo = SafeArrayAlloc(1, nBytes);

    if (!pTo)
        return -1;
    strcpy(pTo, pFrom);
    return 0;
}
