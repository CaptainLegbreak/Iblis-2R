class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
struct Stream_140768890;
int sub_0000000140768890(Stream_140768890* pStream, long long nOffset, unsigned long long nSize, double* pValue);   // 0x0000000140768890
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
__forceinline long UnserializeFloat(IMkvReader* pReader, long long nPos, long long nSize, double& fValue)
{
    return sub_0000000140768890(reinterpret_cast<Stream_140768890*>(pReader), nPos, nSize, &fValue);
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

struct Segment_14076EAE0
{
    IMkvReader* pReader;            // 0x00
};
// libwebm's Track::Info: what the file says of every kind of track.
struct Info_14076EAE0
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

    __forceinline Info_14076EAE0()
        : nUid(0), nDefaultDuration(0), nCodecDelay(0), nSeekPreRoll(0), pName(nullptr), pLanguage(nullptr), pCodecId(nullptr),
          pCodecName(nullptr), pCodecPrivate(nullptr), nCodecPrivateSize(0), bLacing(false)
    {
    }
    int Copy(Info_14076EAE0& tTarget) const;   // 0x000000014076CF80
};
extern const char g_0000000141668540[];   // 0x0000000141668540
extern const char g_0000000141668588[];   // 0x0000000141668588

struct Track_14076EAE0;
struct TrackVtbl_14076EAE0
{
    void* (*pfnDelete)(Track_14076EAE0* pThis, unsigned int nFlags);    // 0x00
};
// The entry that stands for the end of a track.
struct EosEntry_14076EAE0
{
    const void* pVtbl;              // 0x00
    void* pCluster;                 // 0x08
    long nIndex;                    // 0x10

    __forceinline EosEntry_14076EAE0() : pVtbl(g_0000000141668540), pCluster(nullptr), nIndex(static_cast<long>(0x80000000)) {}
};
// libwebm's AudioTrack.
struct Track_14076EAE0
{
    const TrackVtbl_14076EAE0* pVtbl;   // 0x00
    Segment_14076EAE0* pSegment;    // 0x08
    long long nElementStart;        // 0x10
    long long nElementSize;         // 0x18
    Info_14076EAE0 tInfo;           // 0x20
    EosEntry_14076EAE0 tEos;        // 0x90
    void** ppEncodings;             // 0xA8
    void** ppEncodingsEnd;          // 0xB0
    double fRate;                   // 0xB8
    long long nChannels;            // 0xC0
    long long nBitDepth;            // 0xC8

    __forceinline Track_14076EAE0(Segment_14076EAE0* pOwner, long long nStart, long long nSize)
        : pSegment(pOwner), nElementStart(nStart),
          nElementSize(nSize), ppEncodings(nullptr), ppEncodingsEnd(nullptr)
    {
        pVtbl = reinterpret_cast<const TrackVtbl_14076EAE0*>(g_0000000141668588);
    }
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory);
    static long Parse(Segment_14076EAE0* pSegment, const Info_14076EAE0& tInfo, long long nElementStart, long long nElementSize,
                      Track_14076EAE0*& pResult);
};

// Makes an audio track from its description and its settings.
// 0x000000014076EAE0
long Track_14076EAE0::Parse(Segment_14076EAE0* pSegment, const Info_14076EAE0& tInfo, long long nElementStart, long long nElementSize,
                     Track_14076EAE0*& pResult)
{
    if (pResult)
        return -1;
    if (tInfo.nType != 2)
        return -1;
    IMkvReader* const pReader = pSegment->pReader;
    long long nPos = tInfo.nSettingsStart;
    const long long nStop = nPos + tInfo.nSettingsSize;
    double fRead = 8000.0;
    double fRate = fRead;
    long long nChannels = 1;
    long long nBitDepth = 0;
    while (nPos < nStop)
    {
        long long nId, nChildSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nChildSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0xB5)
        {
            nStatus = UnserializeFloat(pReader, nPos, nChildSize, fRead);
            if (nStatus < 0)
                return nStatus;
            fRate = fRead;
            if (fRate <= 0)
                return -2;
        }
        else if (nId == 0x9F)
        {
            nChannels = UnserializeUInt(pReader, nPos, nChildSize);
            if (nChannels <= 0)
                return -2;
        }
        else if (nId == 0x6264)
        {
            nBitDepth = UnserializeUInt(pReader, nPos, nChildSize);
            if (nBitDepth <= 0)
                return -2;
        }
        nPos += nChildSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    Track_14076EAE0* const pTrack = new Track_14076EAE0(pSegment, nElementStart, nElementSize);
    if (!pTrack)
        return -1;
    const int nStatus = tInfo.Copy(pTrack->tInfo);
    if (nStatus)
    {
        pTrack->pVtbl->pfnDelete(pTrack, 1);
        return nStatus;
    }
    pTrack->fRate = fRate;
    pTrack->nChannels = nChannels;
    pTrack->nBitDepth = nBitDepth;
    pResult = pTrack;
    return 0;
}
