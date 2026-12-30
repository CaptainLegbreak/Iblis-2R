// iblis: std:c++17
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

struct Owner_140771A40;
Owner_140771A40* sub_0000000140771A40(Owner_140771A40* pThis);   // 0x0000000140771A40

struct NoThrow_14076D4E0
{
};
extern const NoThrow_14076D4E0 tNoThrow_14076D4E0;
inline void* operator new[](unsigned long long nSize, const NoThrow_14076D4E0&) noexcept
{
    return Allocate(nSize);
}
struct Segment_14076D4E0
{
    IMkvReader* pReader;            // 0x00
};
// libwebm's ContentEncoding.
struct ContentEncoding_14076D4E0
{
    void** ppCompressions;                  // 0x00
    void** ppCompressionsEnd;               // 0x08
    void** ppEncryptions;                   // 0x10
    void** ppEncryptionsEnd;                // 0x18
    unsigned long long nOrder;              // 0x20
    unsigned long long nScope;              // 0x28
    unsigned long long nType;               // 0x30

    __forceinline ContentEncoding_14076D4E0()
        : ppCompressions(nullptr), ppCompressionsEnd(nullptr), ppEncryptions(nullptr), ppEncryptionsEnd(nullptr), nOrder(0),
          nScope(1), nType(0)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
    long Parse(long long nStart, long long nSize, IMkvReader* pReader);   // 0x000000014076C170
};
// libwebm's Track.
struct Track_14076D4E0
{
    const void* pVtbl;              // 0x00
    Segment_14076D4E0* pSegment;           // 0x08
    char aPad10[0x98];
    ContentEncoding_14076D4E0** ppEncodings;       // 0xA8
    ContentEncoding_14076D4E0** ppEncodingsEnd;    // 0xB0

    long ParseContentEncodingsEntry(long long nStart, long long nSize);
};

// Reads the list of a track's content encodings: counts them first.
// 0x000000014076D4E0
long Track_14076D4E0::ParseContentEncodingsEntry(long long nStart, long long nSize)
{
    IMkvReader* const pReader = pSegment->pReader;
    long long nPos = nStart;
    const long long nStop = nStart + nSize;
    int nCount = 0;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x6240)
            ++nCount;
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nCount <= 0)
        return -1;
    ppEncodings = new (tNoThrow_14076D4E0) ContentEncoding_14076D4E0*[nCount];
    if (!ppEncodings)
        return -1;
    ppEncodingsEnd = ppEncodings;
    nPos = nStart;
    while (nPos < nStop)
    {
        long long nId, nElementSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0x6240)
        {
            ContentEncoding_14076D4E0* const pEncoding = new ContentEncoding_14076D4E0();
            if (!pEncoding)
                return -1;
            nStatus = pEncoding->Parse(nPos, nElementSize, pReader);
            if (nStatus)
            {
                sub_0000000140771A40(reinterpret_cast<Owner_140771A40*>(pEncoding));
                return nStatus;
            }
            *ppEncodingsEnd++ = pEncoding;
        }
        nPos += nElementSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    return 0;
}
