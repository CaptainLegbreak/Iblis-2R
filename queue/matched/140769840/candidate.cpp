// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Segment::ParseHeaders: reads all the parts before the first cluster.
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

__forceinline long long GetUIntLength(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768700(reinterpret_cast<IMkvReader_140768700*>(pReader), nPos, nLength);
}
__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}
// libwebm's ParseElementHeader: reads an element's id and size at nPos and moves nPos to its data.
__forceinline long ParseElementHeader(IMkvReader* pReader, long long& nPos, long long nStop, long long& nId, long long& nSize)
{
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    long nLength;
    nId = ReadID(pReader, nPos, nLength);
    if (nId < 0)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos >= nStop)
        return -2;
    nSize = ReadUInt(pReader, nPos, nLength);
    if (nSize < 0 || nLength < 1 || nLength > 8)
        return -2;
    const unsigned long long nCheck = static_cast<unsigned long long>(nPos) + nLength;
    if (nCheck > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}

// new (nothrow): answers nothing when the memory ran out.
__forceinline void* AllocateOrNull(unsigned long long nSize)
{
    void* const p = Allocate(nSize);
    if (!p)
        return nullptr;
    return p;
}
struct SegmentInfo_14076BFA0
{
    long Parse();   // 0x000000014076BFA0
};
struct Tracks_14076EDB0
{
    long Parse();   // 0x000000014076EDB0
};
struct SeekHead_14076A990
{
    long Parse();   // 0x000000014076A990
};
struct Chapters
{
    long ParseEdition(long long nPos, long long nSize);   // 0x000000014076B0E0
};
struct Tags
{
    long ParseTag(long long nPos, long long nSize);   // 0x000000014076BAF0
};
struct Segment_140769840;
struct SegmentInfo_140769840;
struct Tracks_140769840;
struct Cues_140769840;
struct SeekHead_140769840;
struct Chapters_140769840;
struct Tags_140769840;
struct Segment_140769840
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
    char aEos[0x40];                // 0x20
    long long nPos;                 // 0x60
    void* pUnknownSize;             // 0x68
    SeekHead_140769840* pSeekHead;  // 0x70
    SegmentInfo_140769840* pInfo;   // 0x78
    Tracks_140769840* pTracks;      // 0x80
    Cues_140769840* pCues;          // 0x88
    Chapters_140769840* pChapters;  // 0x90
    Tags_140769840* pTags;          // 0x98
};
struct SegmentInfo_140769840
{
    Segment_140769840* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    long long nElementStart;        // 0x18
    long long nElementSize;         // 0x20
    long long nTimecodeScale;       // 0x28
    double fDuration;               // 0x30
    char* pMuxingApp;               // 0x38
    char* pWritingApp;              // 0x40
    char* pTitle;                   // 0x48

    __forceinline SegmentInfo_140769840(Segment_140769840* pOwner, long long start_, long long size_, long long element_start, long long element_size)
        : pSegment(pOwner), nStart(start_), nSize(size_), nElementStart(element_start), nElementSize(element_size), pMuxingApp(nullptr), pWritingApp(nullptr), pTitle(nullptr)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocateOrNull(nSize); }
};
struct Tracks_140769840
{
    Segment_140769840* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    long long nElementStart;        // 0x18
    long long nElementSize;         // 0x20
    void** ppEntries;               // 0x28
    void** ppEntriesEnd;            // 0x30

    __forceinline Tracks_140769840(Segment_140769840* pOwner, long long start_, long long size_, long long element_start, long long element_size)
        : pSegment(pOwner), nStart(start_), nSize(size_), nElementStart(element_start), nElementSize(element_size), ppEntries(nullptr), ppEntriesEnd(nullptr)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocateOrNull(nSize); }
};
struct Cues_140769840
{
    Segment_140769840* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    long long nElementStart;        // 0x18
    long long nElementSize;         // 0x20
    void** ppCuePoints;             // 0x28
    long nCount;                    // 0x30
    long nPreloadCount;             // 0x34
    long long nPos;                 // 0x38

    __forceinline Cues_140769840(Segment_140769840* pOwner, long long start_, long long size_, long long element_start, long long element_size)
        : pSegment(pOwner), nStart(start_), nSize(size_), nElementStart(element_start), nElementSize(element_size), ppCuePoints(nullptr), nCount(0), nPreloadCount(0), nPos(start_)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocateOrNull(nSize); }
};
struct SeekHead_140769840
{
    Segment_140769840* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    long long nElementStart;        // 0x18
    long long nElementSize;         // 0x20
    void* pEntries;                 // 0x28
    int nEntries;                   // 0x30
    void* pVoids;                   // 0x38
    int nVoids;                     // 0x40

    __forceinline SeekHead_140769840(Segment_140769840* pOwner, long long start_, long long size_, long long element_start, long long element_size)
        : pSegment(pOwner), nStart(start_), nSize(size_), nElementStart(element_start), nElementSize(element_size), pEntries(nullptr), nEntries(0), pVoids(nullptr), nVoids(0)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocateOrNull(nSize); }
};
struct Chapters_140769840
{
    Segment_140769840* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    long long nElementStart;        // 0x18
    long long nElementSize;         // 0x20
    void* pEditions;                // 0x28
    int nEditionsSize;              // 0x30
    int nEditionsCount;             // 0x34

    __forceinline Chapters_140769840(Segment_140769840* pOwner, long long start_, long long size_, long long element_start, long long element_size)
        : pSegment(pOwner), nStart(start_), nSize(size_), nElementStart(element_start), nElementSize(element_size), pEditions(nullptr), nEditionsSize(0), nEditionsCount(0)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocateOrNull(nSize); }
    __forceinline long Parse()
    {
        IMkvReader* const pReader = pSegment->pReader;
        long long pos = nStart;
        const long long stop = pos + nSize;
        while (pos < stop)
        {
            long long id, size;
            long status = ParseElementHeader(pReader, pos, stop, id, size);
            if (status < 0)
                return status;
            if (size == 0)
                continue;
            if (id == 0x45B9)
            {
                status = reinterpret_cast<Chapters*>(this)->ParseEdition(pos, size);
                if (status < 0)
                    return status;
            }
            pos += size;
            if (pos > stop)
                return -2;
        }
        if (pos != stop)
            return -2;
        return 0;
    }
};
struct Tags_140769840
{
    Segment_140769840* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    long long nElementStart;        // 0x18
    long long nElementSize;         // 0x20
    void* pTags;                    // 0x28
    int nTagsSize;                  // 0x30
    int nTagsCount;                 // 0x34

    __forceinline Tags_140769840(Segment_140769840* pOwner, long long start_, long long size_, long long element_start, long long element_size)
        : pSegment(pOwner), nStart(start_), nSize(size_), nElementStart(element_start), nElementSize(element_size), pTags(nullptr), nTagsSize(0), nTagsCount(0)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return AllocateOrNull(nSize); }
    __forceinline long Parse()
    {
        IMkvReader* const pReader = pSegment->pReader;
        long long pos = nStart;
        const long long stop = pos + nSize;
        while (pos < stop)
        {
            long long id, size;
            long status = ParseElementHeader(pReader, pos, stop, id, size);
            if (status < 0)
                return status;
            if (size == 0)
                continue;
            if (id == 0x7373)
            {
                status = reinterpret_cast<Tags*>(this)->ParseTag(pos, size);
                if (status < 0)
                    return status;
            }
            pos += size;
            if (pos > stop)
                return -2;
        }
        if (pos != stop)
            return -2;
        return 0;
    }
};

// 0x0000000140769840
long long sub_140769840(Segment_140769840* pThis)
{
    long long total, available;
    const int status = pThis->pReader->Length(&total, &available);
    if (status < 0)
        return status;
    if (total > 0 && available > total)
        return -2;
    const long long segment_stop = (pThis->nSize < 0) ? -1 : pThis->nStart + pThis->nSize;
    if ((segment_stop >= 0 && total >= 0 && segment_stop > total) || (segment_stop >= 0 && pThis->nPos > segment_stop))
        return -2;
    for (;;)
    {
        if ((total >= 0) && (pThis->nPos >= total))
            break;
        if ((segment_stop >= 0) && (pThis->nPos >= segment_stop))
            break;
        long long pos = pThis->nPos;
        const long long element_start = pos;
        unsigned long long rollover_check = pos + 1ULL;
        if (rollover_check > 0x7FFFFFFFFFFFFFFFULL)
            return -2;
        if ((pos + 1) > available)
            return (pos + 1);
        long len;
        long long result = GetUIntLength(pThis->pReader, pos, len);
        if (result < 0)
            return result;
        if (result > 0)
            return (pos + 1);
        if ((segment_stop >= 0) && ((pos + len) > segment_stop))
            return -2;
        if ((pos + len) > available)
            return pos + len;
        const long long idpos = pos;
        const long long id = ReadID(pThis->pReader, idpos, len);
        if (id < 0)
            return -2;
        if (id == 0x1F43B675)
            break;
        pos += len;
        if ((pos + 1) > available)
            return (pos + 1);
        result = GetUIntLength(pThis->pReader, pos, len);
        if (result < 0)
            return result;
        if (result > 0)
            return (pos + 1);
        if ((segment_stop >= 0) && ((pos + len) > segment_stop))
            return -2;
        if ((pos + len) > available)
            return pos + len;
        const long long size = ReadUInt(pThis->pReader, pos, len);
        if (size < 0 || len < 1 || len > 8)
            return size;
        pos += len;
        rollover_check = static_cast<unsigned long long>(pos) + size;
        if (rollover_check > 0x7FFFFFFFFFFFFFFFULL)
            return -2;
        const long long element_size = size + pos - element_start;
        if ((segment_stop >= 0) && ((pos + size) > segment_stop))
            return -2;
        if ((pos + size) > available)
            return pos + size;
        if (id == 0x1549A966)
        {
            if (pThis->pInfo)
                return -2;
            pThis->pInfo = new SegmentInfo_140769840(pThis, pos, size, element_start, element_size);
            if (pThis->pInfo == nullptr)
                return -1;
            const long status = reinterpret_cast<SegmentInfo_14076BFA0*>(pThis->pInfo)->Parse();
            if (status)
                return status;
        }
        else if (id == 0x1654AE6B)
        {
            if (pThis->pTracks)
                return -2;
            pThis->pTracks = new Tracks_140769840(pThis, pos, size, element_start, element_size);
            if (pThis->pTracks == nullptr)
                return -1;
            const long status = reinterpret_cast<Tracks_14076EDB0*>(pThis->pTracks)->Parse();
            if (status)
                return status;
        }
        else if (id == 0x1C53BB6B)
        {
            if (pThis->pCues == nullptr)
            {
                pThis->pCues = new Cues_140769840(pThis, pos, size, element_start, element_size);
                if (pThis->pCues == nullptr)
                    return -1;
            }
        }
        else if (id == 0x114D9B74)
        {
            if (pThis->pSeekHead == nullptr)
            {
                pThis->pSeekHead = new SeekHead_140769840(pThis, pos, size, element_start, element_size);
                if (pThis->pSeekHead == nullptr)
                    return -1;
                const long status = reinterpret_cast<SeekHead_14076A990*>(pThis->pSeekHead)->Parse();
                if (status)
                    return status;
            }
        }
        else if (id == 0x1043A770)
        {
            if (pThis->pChapters == nullptr)
            {
                pThis->pChapters = new Chapters_140769840(pThis, pos, size, element_start, element_size);
                if (pThis->pChapters == nullptr)
                    return -1;
                const long status = pThis->pChapters->Parse();
                if (status)
                    return status;
            }
        }
        else if (id == 0x1254C367)
        {
            if (pThis->pTags == nullptr)
            {
                pThis->pTags = new Tags_140769840(pThis, pos, size, element_start, element_size);
                if (pThis->pTags == nullptr)
                    return -1;
                const long status = pThis->pTags->Parse();
                if (status)
                    return status;
            }
        }
        pThis->nPos = pos + size;
    }
    if (segment_stop >= 0 && pThis->nPos > segment_stop)
        return -2;
    if (pThis->pInfo == nullptr)
        return -2;
    if (pThis->pTracks == nullptr)
        return -2;
    return 0;
}
