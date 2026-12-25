class IMkvReader;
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

struct AllocatorVtbl
{
    void* pfnSlot0;
    void* (*pfnAlloc)(IAllocator* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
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
    const AllocatorVtbl* const pVtbl = *reinterpret_cast<const AllocatorVtbl* const*>(pAllocator); void* (*const pfnAlloc)(IAllocator*, unsigned long long, unsigned long long) = pVtbl->pfnAlloc; return pfnAlloc(pAllocator, nSize, 16);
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
    nPos += nLength;
    if (static_cast<unsigned long long>(nPos) > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}

struct NoThrow_14076EDB0
{
};
extern const NoThrow_14076EDB0 tNoThrow_14076EDB0;
inline void* operator new[](unsigned long long nSize, const NoThrow_14076EDB0&) noexcept
{
    return Allocate(nSize);
}
struct Segment_14076EDB0
{
    IMkvReader* pReader;            // 0x00
};
struct Track_14076EDB0;
// libwebm's Tracks.
struct Tracks_14076EDB0
{
    Segment_14076EDB0* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    char aPad18[0x10];
    Track_14076EDB0** ppTracks;     // 0x28
    Track_14076EDB0** ppTracksEnd;  // 0x30

    long ParseTrackEntry(long long nTrackStart, long long nTrackSize, long long nElementStart, long long nElementSize,
                         Track_14076EDB0*& pResult);   // 0x000000014076F030
    long Parse();
};

// Reads the tracks: counts them first.
// 0x000000014076EDB0
long Tracks_14076EDB0::Parse()
{
    const long long nStop = nStart + nSize;
    IMkvReader* pSegmentReader = pSegment->pReader;
    IMkvReader*& pReader = pSegmentReader;      // non-original: the reference decides the registers
    int nCount = 0;
    long long nPos = nStart;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nElementSize == 0)
            continue;
        if (nId == 0xAE)
            ++nCount;
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    if (nCount <= 0)
        return 0;
    Track_14076EDB0** const ppNew = new (tNoThrow_14076EDB0) Track_14076EDB0*[nCount];
    if (!ppNew)
    {
        ppTracks = ppNew;
        return -1;
    }
    ppTracks = ppNew;
    ppTracksEnd = ppNew;
    nPos = nStart;
    while (nPos < nStop)
    {
        const long long nElementStart = nPos;
        long long nId, nPayloadSize;
        const long nHeader = ParseElementHeader(pReader, nPos, nStop, nId, nPayloadSize);
        if (nHeader < 0)
            return nHeader;
        if (nPayloadSize == 0)
            continue;
        const long long nPayloadStop = nPos + nPayloadSize;
        long long nElementSize; nElementSize = nPayloadStop; nElementSize -= nElementStart;
        if (nId == 0xAE)
        {
            Track_14076EDB0*& pTrack = *ppTracksEnd;
            pTrack = nullptr;
            const long nStatus = ParseTrackEntry(nPos, nPayloadSize, nElementStart, nElementSize, pTrack);
            if (nStatus)
                return nStatus;
            if (pTrack)
                ++ppTracksEnd;
        }
        nPos = nPayloadStop;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    return 0;
}
