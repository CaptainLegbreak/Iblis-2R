class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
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

__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
}
__forceinline long long UnserializeUInt(IMkvReader* pReader, long long nPos, long long nSize)
{
    return sub_00000001407687F0(reinterpret_cast<Reader_1407687F0*>(pReader), nPos, nSize);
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

struct D2Object14076A970Strc;
D2Object14076A970Strc* sub_000000014076A970(D2Object14076A970Strc* pObject);   // 0x000000014076A970

struct NoThrow_14076A990
{
};
extern const NoThrow_14076A990 tNoThrow_14076A990;
inline void* operator new[](unsigned long long nSize, const NoThrow_14076A990&) noexcept
{
    return Allocate(nSize);
}
struct Segment_14076A990
{
    IMkvReader* pReader;            // 0x00
};
// libwebm's SeekHead: where the parts of the file are.
struct SeekEntry_14076A990
{
    long long nId;                  // 0x00
    long long nPos;                 // 0x08
    long long nElementStart;        // 0x10
    long long nElementSize;         // 0x18

    __forceinline SeekEntry_14076A990() { sub_000000014076A970(reinterpret_cast<D2Object14076A970Strc*>(this)); }
};
struct VoidElement_14076A990
{
    long long nElementStart;        // 0x00
    long long nElementSize;         // 0x08
};
struct SeekHead_14076A990
{
    Segment_14076A990* pSegment;    // 0x00
    long long nStart;               // 0x08
    long long nSize;                // 0x10
    char aPad18[0x10];
    SeekEntry_14076A990* pEntries;  // 0x28
    int nEntries;                   // 0x30
    VoidElement_14076A990* pVoids;  // 0x38
    int nVoids;                     // 0x40

    __forceinline static bool ParseEntry(IMkvReader* pReader, long long nStart, long long nSize, SeekEntry_14076A990* pEntry)
    {
        if (nSize <= 0)
            return false;
        long long nPos = nStart;
        const long long nStop = nStart + nSize;
        long nLength;
        const long long nSeekId = ReadID(pReader, nPos, nLength);
        if (nSeekId != 0x53AB)
            return false;
        if (nPos + nLength > nStop)
            return false;
        nPos += nLength;
        const long long nSeekIdSize = ReadUInt(pReader, nPos, nLength);
        if (nSeekIdSize <= 0)
            return false;
        if (nPos + nLength > nStop)
            return false;
        nPos += nLength;
        if (nPos + nSeekIdSize > nStop)
            return false;
        pEntry->nId = ReadID(pReader, nPos, nLength);
        if (pEntry->nId <= 0)
            return false;
        if (nLength != nSeekIdSize)
            return false;
        nPos += nSeekIdSize;
        const long long nSeekPosition = ReadID(pReader, nPos, nLength);
        if (nSeekPosition != 0x53AC)
            return false;
        if (nPos + nLength > nStop)
            return false;
        nPos += nLength;
        const long long nSeekPositionSize = ReadUInt(pReader, nPos, nLength);
        if (nSeekPositionSize <= 0)
            return false;
        if (nPos + nLength > nStop)
            return false;
        nPos += nLength;
        if (nPos + nSeekPositionSize > nStop)
            return false;
        pEntry->nPos = UnserializeUInt(pReader, nPos, nSeekPositionSize);
        if (pEntry->nPos < 0)
            return false;
        nPos += nSeekPositionSize;
        if (nPos != nStop)
            return false;
        return true;
    }
    long Parse();
};

// Reads the list of places: counts the entries and the unused elements first.
// 0x000000014076A990
long SeekHead_14076A990::Parse()
{
    IMkvReader* const pReader = pSegment->pReader;
    long long nPos = nStart;
    const long long nStop = nStart + nSize;
    int nSeeks = 0;
    int nVoidElements = 0;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x4DBB)
            ++nSeeks;
        else if (nId == 0xEC)
            ++nVoidElements;
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    if (nSeeks > 0)
    {
        pEntries = new (tNoThrow_14076A990) SeekEntry_14076A990[nSeeks];
        if (!pEntries)
            return -1;
    }
    if (nVoidElements > 0)
    {
        pVoids = new (tNoThrow_14076A990) VoidElement_14076A990[nVoidElements];
        if (!pVoids)
            return -1;
    }
    SeekEntry_14076A990* pEntry = pEntries;
    VoidElement_14076A990* pVoid = pVoids;
    nPos = nStart;
    while (nPos < nStop)
    {
        const long long nIdPos = nPos;
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x4DBB && nSeeks > 0)
        {
            if (ParseEntry(pReader, nPos, nElementSize, pEntry))
            {
                SeekEntry_14076A990& tEntry = *pEntry++;
                tEntry.nElementStart = nIdPos;
                tEntry.nElementSize = (nPos + nElementSize) - nIdPos;
            }
        }
        else if (nId == 0xEC && nVoidElements > 0)
        {
            VoidElement_14076A990& tVoid = *pVoid++;
            tVoid.nElementStart = nIdPos;
            tVoid.nElementSize = (nPos + nElementSize) - nIdPos;
        }
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    nEntries = static_cast<int>(pEntry - pEntries);
    nVoids = static_cast<int>(pVoid - pVoids);
    return 0;
}
