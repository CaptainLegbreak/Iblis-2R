// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Segment::GetNext: the cluster after a given one, which it may have to look for.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

class IMkvReader_140768700;
long long sub_0000000140768700(IMkvReader_140768700* pReader, long long nPosition, long& nLength);   // 0x0000000140768700
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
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

__forceinline long long GetUIntLength(IMkvReader* pReader, const long long& nPos, long& nLength)
{
    return sub_0000000140768700(reinterpret_cast<IMkvReader_140768700*>(pReader), nPos, nLength);
}
__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}

struct Cursor_140770410;
struct Source_140770410;
Cursor_140770410* sub_0000000140770410(Source_140770410* pSource, int nMode, long long nOffset);   // 0x0000000140770410
struct Item_14076A7B0;
struct List_14076A7B0
{
    bool Insert(Item_14076A7B0* pItem, long long nIndex);   // 0x000000014076A7B0
};
struct Segment_140770580;
long sub_0000000140770580(const Segment_140770580* pSegment, long long off, long long& pos, long& len);   // 0x0000000140770580
struct Cluster_1407704E0;
void* sub_00000001407704E0(Cluster_1407704E0* pThis);   // 0x00000001407704E0
struct Cluster_14076AE50;
struct Block_14076AE50
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10
};
struct BlockEntry_14076AE50
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual const Block_14076AE50* GetBlock() const = 0;
    virtual int GetKind() const = 0;

    Cluster_14076AE50* pCluster;    // 0x08
    long nIndex;                    // 0x10

    bool EOS() const { return GetKind() == 0; }
};
struct SegmentInfo_14076AE50
{
    char aPad00[0x28];
    long long nTimecodeScale;       // 0x28
};
struct Segment_14076AE50;
struct Cluster_14076AE50
{
    Segment_14076AE50* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_14076AE50** pEntries;       // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C

    __forceinline long long GetPosition() const;
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
    __forceinline ~Cluster_14076AE50() { sub_00000001407704E0(reinterpret_cast<Cluster_1407704E0*>(this)); }
};
struct Segment_14076AE50
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
    char tEos[0x40];         // 0x20
    long long nPos;                 // 0x60
    char aPad68[0x10];
    SegmentInfo_14076AE50* pInfo;   // 0x78
    char aPad80[0x20];
    Cluster_14076AE50** ppClusters; // 0xA0
    long nClusterCount;             // 0xA8
    long nClusterPreloadCount;      // 0xAC
    long nClusterSize;              // 0xB0
};
__forceinline long long Cluster_14076AE50::GetPosition() const
{
    const long long pos = nElementStart - pSegment->nStart;
    return pos;
}

// 0x000000014076AE50
const Cluster_14076AE50* sub_14076AE50(Segment_14076AE50* pThis, const Cluster_14076AE50* pCurr)
{
    long idx = pCurr->nIndex;
    if (idx >= 0)
    {
        ++idx;
        if (idx >= pThis->nClusterCount)
            return reinterpret_cast<const Cluster_14076AE50*>(pThis->tEos);
        Cluster_14076AE50* const pNext = pThis->ppClusters[idx];
        return pNext;
    }
    long long pos = pCurr->nElementStart;
    const long long stop = pThis->nStart + pThis->nSize;
    {
        long len;
        long long result = GetUIntLength(pThis->pReader, pos, len);
        if (result != 0)
            return nullptr;
        const long long id = ReadID(pThis->pReader, pos, len);
        if (id != 0x1F43B675)
            return nullptr;
        pos += len;
        result = GetUIntLength(pThis->pReader, pos, len);
        const long long size = ReadUInt(pThis->pReader, pos, len);
        pos += len;
        pos += size;
    }
    long long off_next = 0;
    while (pos < stop)
    {
        long len;
        long long result = GetUIntLength(pThis->pReader, pos, len);
        if (result != 0)
            return nullptr;
        const long long idpos = pos;
        const long long id = ReadID(pThis->pReader, idpos, len);
        if (id < 0)
            return nullptr;
        pos += len;
        result = GetUIntLength(pThis->pReader, pos, len);
        const long long size = ReadUInt(pThis->pReader, pos, len);
        pos += len;
        if (size == 0)
            continue;
        if (id == 0x1F43B675)
        {
            const long long off_next_ = idpos - pThis->nStart;
            long long pos_;
            long len_;
            const long status = sub_0000000140770580(reinterpret_cast<const Segment_140770580*>(pThis), off_next_, pos_, len_);
            if (status > 0)
            {
                off_next = off_next_;
                break;
            }
        }
        pos += size;
    }
    if (off_next <= 0)
        return nullptr;
    Cluster_14076AE50** const ii = pThis->ppClusters + pThis->nClusterCount;
    Cluster_14076AE50** i = ii;
    Cluster_14076AE50** const jj = ii + pThis->nClusterPreloadCount;
    Cluster_14076AE50** j = jj;
    while (i < j)
    {
        Cluster_14076AE50** const k = i + (j - i) / 2;
        Cluster_14076AE50* const pNext = *k;
        const long long pos = pNext->GetPosition();
        if (pos < off_next)
            i = k + 1;
        else if (pos > off_next)
            j = k;
        else
            return pNext;
    }
    Cluster_14076AE50* const pNext = reinterpret_cast<Cluster_14076AE50*>(sub_0000000140770410(reinterpret_cast<Source_140770410*>(pThis), -1, off_next));
    if (pNext == nullptr)
        return nullptr;
    const long long idx_next = i - pThis->ppClusters;
    if (!reinterpret_cast<List_14076A7B0*>(pThis)->Insert(reinterpret_cast<Item_14076A7B0*>(pNext), idx_next))
    {
        delete pNext;
        return nullptr;
    }
    return pNext;
}
