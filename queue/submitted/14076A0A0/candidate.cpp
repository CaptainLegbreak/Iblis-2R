// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Segment::DoLoadCluster: finds the file's next cluster.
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
struct Segment_140770580;
long sub_0000000140770580(const Segment_140770580* pSegment, long long off, long long& pos, long& len);   // 0x0000000140770580
struct Cluster_1407704E0;
void* sub_00000001407704E0(Cluster_1407704E0* pThis);   // 0x00000001407704E0
// new (nothrow): answers nothing when the memory ran out.
__forceinline void* AllocateOrNull(unsigned long long nSize)
{
    void* const p = Allocate(nSize);
    if (!p)
        return nullptr;
    return p;
}
struct Cues_14076A0A0;
struct Tracks_14076A0A0;
struct Cluster_14076A0A0;
struct Cluster_14076F7C0;
int sub_000000014076FB90(const Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076FB90
struct Block_14076A0A0
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10
};
struct BlockEntry_14076A0A0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual const Block_14076A0A0* GetBlock() const = 0;
    virtual int GetKind() const = 0;

    Cluster_14076A0A0* pCluster;    // 0x08
    long nIndex;                    // 0x10

    bool EOS() const { return GetKind() == 0; }
};
struct SegmentInfo_14076A0A0
{
    char aPad00[0x28];
    long long nTimecodeScale;       // 0x28
};
struct Segment_14076A0A0;
struct Cluster_14076A0A0
{
    Segment_14076A0A0* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_14076A0A0** pEntries;       // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C

    __forceinline long long GetPosition() const;
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
    __forceinline ~Cluster_14076A0A0() { sub_00000001407704E0(reinterpret_cast<Cluster_1407704E0*>(this)); }
};
struct Segment_14076A0A0
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
    char tEos[0x40];         // 0x20
    long long nPos;                 // 0x60
    Cluster_14076A0A0* pUnknownSize; // 0x68
    void* pSeekHead;                // 0x70
    SegmentInfo_14076A0A0* pInfo;   // 0x78
    Tracks_14076A0A0* pTracks;      // 0x80
    Cues_14076A0A0* pCues;          // 0x88
    void* pChapters;                // 0x90
    void* pTags;                    // 0x98
    Cluster_14076A0A0** ppClusters; // 0xA0
    long nClusterCount;             // 0xA8
    long nClusterPreloadCount;      // 0xAC
    long nClusterSize;              // 0xB0
};
__forceinline long long Cluster_14076A0A0::GetPosition() const
{
    const long long pos = nElementStart - pSegment->nStart;
    return pos;
}
// libwebm's Cues: the file's index.
struct Cues_14076A0A0
{
    Segment_14076A0A0* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    long long nElementStart;        // 0x18
    long long nElementSize;         // 0x20
    void** ppCuePoints;             // 0x28
    long nCount;                    // 0x30
    long nPreloadCount;             // 0x34
    long long nPos;                 // 0x38

    __forceinline Cues_14076A0A0(Segment_14076A0A0* pOwner, long long start_, long long size_, long long element_start, long long element_size)
        : pSegment(pOwner), nStart(start_), nSize(size_), nElementStart(element_start), nElementSize(element_size), ppCuePoints(nullptr),
          nCount(0), nPreloadCount(0), nPos(start_)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocateOrNull(nSize); }
};
struct Cluster_14076A5C0;
struct Segment_14076A5C0
{
    bool AppendCluster(Cluster_14076A5C0* pCluster);   // 0x000000014076A5C0
};

__forceinline long DoLoadClusterUnknownSize(Segment_14076A0A0* pThis, long long& pos, long& len)
{
    if (pThis->nPos >= 0 || pThis->pUnknownSize == nullptr)
        return -1;
    const long status = sub_000000014076FB90(reinterpret_cast<const Cluster_14076F7C0*>(pThis->pUnknownSize), pos, len);
    if (status < 0)
        return status;
    if (status == 0)
        return 2;
    const long long start = pThis->pUnknownSize->nElementStart;
    const long long size = pThis->pUnknownSize->nElementSize;
    if (size < 0)
        return -2;
    const long long stop = start + size;
    pThis->pUnknownSize = nullptr;
    pos = stop;
    pThis->nPos = stop;
    return 2;
}

// 0x000000014076A0A0
long sub_14076A0A0(Segment_14076A0A0* pThis, long long& pos, long& len)
{
    if (pThis->nPos < 0)
        return DoLoadClusterUnknownSize(pThis, pos, len);
    long long total, avail;
    long status = pThis->pReader->Length(&total, &avail);
    if (status < 0)
        return status;
    if (total >= 0 && avail > total)
        return -2;
    const long long segment_stop = (pThis->nSize < 0) ? -1 : pThis->nStart + pThis->nSize;
    long long cluster_off = -1;
    long long cluster_size = -1;
    for (;;)
    {
        if ((total >= 0) && (pThis->nPos >= total))
            return 1;
        if ((segment_stop >= 0) && (pThis->nPos >= segment_stop))
            return 1;
        pos = pThis->nPos;
        if ((pos + 1) > avail)
        {
            len = 1;
            return -3;
        }
        long long result = GetUIntLength(pThis->pReader, pos, len);
        if (result < 0)
            return static_cast<long>(result);
        if (result > 0)
            return -3;
        if ((segment_stop >= 0) && ((pos + len) > segment_stop))
            return -2;
        if ((pos + len) > avail)
            return -3;
        const long long idpos = pos;
        const long long id = ReadID(pThis->pReader, idpos, len);
        if (id < 0)
            return -2;
        pos += len;
        if ((pos + 1) > avail)
        {
            len = 1;
            return -3;
        }
        result = GetUIntLength(pThis->pReader, pos, len);
        if (result < 0)
            return static_cast<long>(result);
        if (result > 0)
            return -3;
        if ((segment_stop >= 0) && ((pos + len) > segment_stop))
            return -2;
        if ((pos + len) > avail)
            return -3;
        const long long size = ReadUInt(pThis->pReader, pos, len);
        if (size < 0)
            return static_cast<long>(size);
        const long n = len;
        pos += n;
        if (size == 0)
        {
            pThis->nPos = pos;
            continue;
        }
        const long long unknown_size = (1LL << (7 * n)) - 1;
        if ((segment_stop >= 0) && (size != unknown_size) && ((pos + size) > segment_stop))
            return -2;
        if (id == 0x1C53BB6B)
        {
            if (size == unknown_size)
                return -2;
            if (pThis->pCues == nullptr)
            {
                if (static_cast<int>(cluster_off)) { for (int nOnce = 1; nOnce; --nOnce) {} }   // non-original: leaves no code; it only settles which registers hold two values
                const long long element_size = (pos - idpos) + size;
                pThis->pCues = new Cues_14076A0A0(pThis, pos, size, idpos, element_size);
                if (pThis->pCues == nullptr)
                    return -1;
            }
            pThis->nPos = pos + size;
            continue;
        }
        if (id != 0x1F43B675)
        {
            if (size == unknown_size)
                return -2;
            pThis->nPos = pos + size;
            continue;
        }
        cluster_off = idpos - pThis->nStart;
        if (size != unknown_size)
            cluster_size = size;
        break;
    }
    if (cluster_off < 0)
        return -2;
        {
    long long pos_;
    long len_;
    status = sub_0000000140770580(reinterpret_cast<const Segment_140770580*>(pThis), cluster_off, pos_, len_);
    if (status < 0)
    {
        pos = pos_;
        len = len_;
        return status;
    }
    }
    const long idx = pThis->nClusterCount;
    if (pThis->nClusterPreloadCount > 0)
    {
        if (idx >= pThis->nClusterSize)
            return -2;
        Cluster_14076A0A0* const pCluster = pThis->ppClusters[idx];
        if (pCluster == nullptr || pCluster->nIndex >= 0)
            return -2;
        const long long off = pCluster->GetPosition();
        if (off < 0)
            return -2;
        if (off == cluster_off)
        {
            if (status == 0)
                return -2;
            if (cluster_size >= 0)
                pos += cluster_size;
            else
            {
                const long long element_size = pCluster->nElementSize;
                if (element_size <= 0)
                    return -2;
                pos = pCluster->nElementStart + element_size;
            }
            const long long pos2 = pos;
            pCluster->nIndex = idx;
            ++pThis->nClusterCount;
            --pThis->nClusterPreloadCount;
            pThis->nPos = pos2;
            if (segment_stop >= 0 && pThis->nPos > segment_stop)
                return -2;
            return 0;
        }
    }
    if (status == 0)
    {
        if (cluster_size >= 0)
            pos += cluster_size;
        if ((total >= 0) && (pos >= total))
        {
            pThis->nPos = total;
            return 1;
        }
        if ((segment_stop >= 0) && (pos >= segment_stop))
        {
            pThis->nPos = segment_stop;
            return 1;
        }
        pThis->nPos = pos;
        return 2;
    }
    Cluster_14076A0A0* const pCluster = reinterpret_cast<Cluster_14076A0A0*>(sub_0000000140770410(reinterpret_cast<Source_140770410*>(pThis), idx, cluster_off));
    if (pCluster == nullptr)
        return -1;
    if (!reinterpret_cast<Segment_14076A5C0*>(pThis)->AppendCluster(reinterpret_cast<Cluster_14076A5C0*>(pCluster)))
    {
        delete pCluster;
        return -1;
    }
    const long long pos3 = pos;
    if (cluster_size >= 0)
    {
        pos = pos3 + cluster_size;
        pThis->nPos = pos;
        if (segment_stop > 0 && pThis->nPos > segment_stop)
            return -2;
        return 0;
    }
    pThis->pUnknownSize = pCluster;
    pThis->nPos = -pos3;
    return 0;
}
