// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Track::Info::Clear.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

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
    return pAllocator->Alloc(nSize, 16);
}


__forceinline void DeleteArray(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
struct Info_14076CD90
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

    void Clear();
};

// 0x000000014076CD90
void Info_14076CD90::Clear()
{
    DeleteArray(pName);
    pName = nullptr;
    DeleteArray(pLanguage);
    pLanguage = nullptr;
    DeleteArray(pCodecId);
    pCodecId = nullptr;
    DeleteArray(pCodecPrivate);
    pCodecPrivate = nullptr;
    nCodecPrivateSize = 0;
    DeleteArray(pCodecName);
    pCodecName = nullptr;
}
