// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Cluster::CreateBlock, with CreateSimpleBlock inlined.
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
    void* p = pAllocator->Alloc(nSize, 16);
    if (!p)
        return nullptr;
    return p;
}


struct nothrow_t {};
static const nothrow_t nothrow;
__forceinline void* operator new(unsigned long long nSize, const nothrow_t&) noexcept
{
    return Allocate(nSize);
}
__forceinline void* operator new[](unsigned long long nSize, const nothrow_t&) noexcept
{
    return Allocate(nSize);
}
__forceinline void Release(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct BlockEntry_140770900;
struct Segment_140770900
{
    IMkvReader* pReader;            // 0x00
};
struct Cluster_140770900
{
    Segment_140770900* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_140770900** pEntries;          // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C
};
// Where a block's extra data (a video's alpha channel) is.
struct Additions_140770900
{
    long long nPos = -1;            // 0x00
    long long nSize = 0;            // 0x08
    long long nId = 0;              // 0x10
    long long nDataPos = -1;        // 0x18
    long long nDataSize = 0;        // 0x20
};
struct Block_140770900
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10
    short nTimecode;                // 0x18
    unsigned char nFlags;           // 0x1A
    void* pFrames;                  // 0x20
    int nFrames;                    // 0x28
    Additions_140770900 tAdditions; // 0x30
    long long nDiscardPadding;      // 0x58
    Block_140770900(long long start, long long size, long long discard_padding)
        : nStart(start), nSize(size), nTrack(0), nTimecode(-1), nFlags(0), pFrames(nullptr), nFrames(-1), nDiscardPadding(discard_padding)
    {
    }
};
long sub_0000000140771030(Block_140770900* pThis, const Cluster_140770900* pCluster);   // 0x0000000140771030
struct BlockEntry_140770900
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual const Block_140770900* GetBlock() const = 0;

    Cluster_140770900* pCluster;    // 0x08
    long nIndex;                    // 0x10

    BlockEntry_140770900(Cluster_140770900* p, long idx) : pCluster(p), nIndex(idx) {}
};
extern const void* const g_00000001416685A0[];   // 0x00000001416685A0
struct SimpleBlock_140770900 : BlockEntry_140770900
{
    Block_140770900 tBlock;         // 0x18

    SimpleBlock_140770900(Cluster_140770900* p, long idx, long long start, long long size)
        : BlockEntry_140770900(p, idx), tBlock(start, size, 0)
    {
    }
    void* Destroy(unsigned int nFlags) override;   // 0x0000000140771C40
    const Block_140770900* GetBlock() const override;   // 0x0000000140378310
    long Parse() { return sub_0000000140771030(&tBlock, pCluster); }
};
long sub_0000000140770BA0(Cluster_140770900* pThis, long long start_offset, long long size, long long discard_padding);   // 0x0000000140770BA0

__forceinline long CreateSimpleBlock(Cluster_140770900* pThis, long long st, long long sz)
{
    const long idx = pThis->nEntriesCount;
    BlockEntry_140770900** const ppEntry = pThis->pEntries + idx;
    BlockEntry_140770900*& pEntry = *ppEntry;
    pEntry = new (nothrow) SimpleBlock_140770900(pThis, idx, st, sz);
    if (pEntry == nullptr)
        return -1;
    SimpleBlock_140770900* const p = static_cast<SimpleBlock_140770900*>(pEntry);
    const long status = p->Parse();
    if (status == 0)
    {
        ++pThis->nEntriesCount;
        return 0;
    }
    if (pEntry)
        pEntry->Destroy(1);
    pEntry = nullptr;
    return status;
}

// 0x0000000140770900
long sub_140770900(Cluster_140770900* pThis, long long id, long long pos, long long size, long long discard_padding)
{
    if (id != 0xA0 && id != 0xA3)
        return -1;
    if (pThis->nEntriesCount < 0)
    {
        pThis->nEntriesSize = 1024;
        BlockEntry_140770900** const pNew = new (nothrow) BlockEntry_140770900*[pThis->nEntriesSize];
        pThis->pEntries = pNew;
        if (pNew == nullptr)
            return -1;
        pThis->nEntriesCount = 0;
    }
    else
    {
        if (pThis->nEntriesCount >= pThis->nEntriesSize)
        {
            const long entries_size = 2 * pThis->nEntriesSize;
            BlockEntry_140770900** const entries = new (nothrow) BlockEntry_140770900*[entries_size];
            if (!entries)
                return -1;
            BlockEntry_140770900** src = pThis->pEntries;
            BlockEntry_140770900** const src_end = src + pThis->nEntriesCount;
            BlockEntry_140770900** dst = entries;
            while (src != src_end)
                *dst++ = *src++;
            Release(pThis->pEntries);
            pThis->pEntries = entries;
            pThis->nEntriesSize = entries_size;
        }
    }
    if (id == 0xA0)
        return sub_0000000140770BA0(pThis, pos, size, discard_padding);
    else
        return CreateSimpleBlock(pThis, pos, size);
}
