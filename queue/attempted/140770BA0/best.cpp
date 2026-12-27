// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Cluster::CreateBlockGroup.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
struct IReader_00000001407689C0;
int sub_00000001407689C0(IReader_00000001407689C0* pReader, long long nOffset, long long nSize, long long* pValue);   // 0x00000001407689C0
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

__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}
__forceinline long long UnserializeUInt(IMkvReader* pReader, long long nPos, long long nSize)
{
    return sub_00000001407687F0(reinterpret_cast<Reader_1407687F0*>(pReader), nPos, nSize);
}
__forceinline long UnserializeInt(IMkvReader* pReader, long long nPos, long long nSize, long long& nValue)
{
    return sub_00000001407689C0(reinterpret_cast<IReader_00000001407689C0*>(pReader), nPos, nSize, &nValue);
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

struct BlockEntry_140770BA0;
struct Segment_140770BA0
{
    IMkvReader* pReader;            // 0x00
};
struct Cluster_140770BA0
{
    Segment_140770BA0* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_140770BA0** pEntries;          // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C
};
// Where a block's extra data (a video's alpha channel) is.
struct Additions_140770BA0
{
    long long nPos = -1;            // 0x00
    long long nSize = 0;            // 0x08
    long long nId = 0;              // 0x10
    long long nDataPos = -1;        // 0x18
    long long nDataSize = 0;        // 0x20
};
struct Block_140770BA0
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10
    short nTimecode;                // 0x18
    unsigned char nFlags;           // 0x1A
    void* pFrames;                  // 0x20
    int nFrames;                    // 0x28
    Additions_140770BA0 tAdditions; // 0x30
    long long nDiscardPadding;      // 0x58
    Block_140770BA0(long long start, long long size, const Additions_140770BA0& additions, long long discard_padding)
        : nStart(start), nSize(size), nTrack(0), nTimecode(-1), nFlags(0), pFrames(nullptr), nFrames(-1), tAdditions(additions), nDiscardPadding(discard_padding)
    {
    }
    void SetKey(bool bKey)
    {
        if (bKey)
            nFlags |= static_cast<unsigned char>(1 << 7);
        else
            nFlags &= 0x7F;
    }
};
long sub_0000000140771030(Block_140770BA0* pThis, const Cluster_140770BA0* pCluster);   // 0x0000000140771030
struct BlockEntry_140770BA0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual const Block_140770BA0* GetBlock() const = 0;

    Cluster_140770BA0* pCluster;    // 0x08
    long nIndex;                    // 0x10

    BlockEntry_140770BA0(Cluster_140770BA0* p, long idx) : pCluster(p), nIndex(idx) {}
};
struct BlockGroup_140770BA0 : BlockEntry_140770BA0
{
    Block_140770BA0 tBlock;         // 0x18
    long long nPrev;                // 0x78
    long long nNext;                // 0x80
    long long nDuration;            // 0x88

    BlockGroup_140770BA0(Cluster_140770BA0* p, long idx, long long start, long long size, const Additions_140770BA0& additions, long long prev, long long next, long long duration, long long discard_padding)
        : BlockEntry_140770BA0(p, idx), tBlock(start, size, additions, discard_padding), nPrev(prev), nNext(next), nDuration(duration)
    {
    }
    void* Destroy(unsigned int nFlags) override;
    const Block_140770BA0* GetBlock() const override;
    long Parse()
    {
        const long status = sub_0000000140771030(&tBlock, pCluster);
        if (status)
            return status;
        tBlock.SetKey((nPrev > 0) && (nNext <= 0));
        return 0;
    }
};

// 0x0000000140770BA0
long sub_140770BA0(Cluster_140770BA0* pThis, long long start_offset, long long size, long long discard_padding)
{
    IMkvReader* const pReader = pThis->pSegment->pReader;
    long long pos = start_offset;
    const long long stop = start_offset + size;
    long long prev = 1;
    long long next = 0;
    long long duration = -1;
    long long bpos = -1;
    long long bsize = -1;
    Additions_140770BA0 additions;
    while (pos < stop)
    {
        long len;
        const long long id = ReadID(pReader, pos, len);
        if (id < 0 || (pos + len) > stop)
            return -2;
        pos += len;
        const long long size = ReadUInt(pReader, pos, len);
        pos += len;
        if (id == 0xA1)
        {
            if (bpos < 0)
            {
                bpos = pos;
                bsize = size;
            }
        }
        else if (id == 0x9B)
        {
            if (size > 8)
                return -2;
            duration = UnserializeUInt(pReader, pos, size);
            if (duration < 0)
                return -2;
        }
        else if (id == 0xFB)
        {
            if (size > 8 || size <= 0)
                return -2;
            const long size_ = static_cast<long>(size);
            long long time;
            long status = UnserializeInt(pReader, pos, size_, time);
            if (status != 0)
                return -1;
            if (time <= 0)
                prev = time;
            else
                next = time;
        }
        else if (id == 0x75A1)
        {
            additions.nPos = pos;
            additions.nSize = size;
            continue;
        }
        else if (id == 0xA6)
        {
            continue;
        }
        else if (id == 0xEE)
        {
            unsigned char b = 0;
            long status = pReader->Read(pos, 1, &b);
            if (status < 0)
                return -2;
            if (status > 0)
                return -3;
            additions.nId = b;
        }
        else if (id == 0xA5)
        {
            additions.nDataPos = pos;
            additions.nDataSize = size;
        }
        pos += size;
        if (pos > stop)
            return -2;
    }
    if (bpos < 0)
        return -2;
    if (pos != stop)
        return -2;
    const long idx = pThis->nEntriesCount;
    BlockEntry_140770BA0** const ppEntry = pThis->pEntries + idx;
    BlockEntry_140770BA0*& pEntry = *ppEntry;
    pEntry = new (nothrow) BlockGroup_140770BA0(pThis, idx, bpos, bsize, additions, prev, next, duration, discard_padding);
    if (pEntry == nullptr)
        return -1;
    BlockGroup_140770BA0* const p = static_cast<BlockGroup_140770BA0*>(pEntry);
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
