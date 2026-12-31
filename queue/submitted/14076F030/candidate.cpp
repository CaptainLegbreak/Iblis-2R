// iblis: std:c++17
class IMkvReader
{
public:
    virtual int Read(long long pos, long len, unsigned char* buf);
};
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
    const unsigned long long nCheck = static_cast<unsigned long long>(nPos) + nLength;
    if (nCheck > 0x7FFFFFFFFFFFFFFFULL)
        return -2;
    nPos += nLength;
    if (nStop >= 0 && nPos > nStop)
        return -2;
    return 0;
}

struct Segment_14076F030
{
    IMkvReader* pReader;            // 0x00
};
struct Settings_14076F030
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
};
// libwebm's Track::Info: what the file says of every kind of track.
struct Info_14076F030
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
    Settings_14076F030 tSettings;           // 0x60

    __forceinline Info_14076F030()
        : nUid(0), nDefaultDuration(0), nCodecDelay(0), nSeekPreRoll(0), pName(nullptr), pLanguage(nullptr), pCodecId(nullptr),
          pCodecName(nullptr), pCodecPrivate(nullptr), nCodecPrivateSize(0), bLacing(false)
    {
    }
    ~Info_14076F030() { Clear(); }
    void Clear();   // 0x000000014076CD90
    int Copy(Info_14076F030& tTarget) const;   // 0x000000014076CF80
};
extern const char g_0000000141668540[];   // 0x0000000141668540
extern const char g_0000000141668588[];   // 0x0000000141668588

struct Track_14076F030;
struct TrackVtbl_14076F030
{
    void* (*pfnDelete)(Track_14076F030* pThis, unsigned int nFlags);    // 0x00
};
// The entry that stands for the end of a track.
struct EosEntry_14076F030
{
    const void* pVtbl;              // 0x00
    void* pCluster;                 // 0x08
    long nIndex;                    // 0x10

    __forceinline EosEntry_14076F030() : pVtbl(g_0000000141668540), pCluster(nullptr), nIndex(static_cast<long>(0x80000000)) {}
};
// libwebm's Track.
struct Track_14076F030
{
    const TrackVtbl_14076F030* pVtbl;   // 0x00
    Segment_14076F030* pSegment;    // 0x08
    long long nElementStart;        // 0x10
    long long nElementSize;         // 0x18
    Info_14076F030 tInfo;           // 0x20
    EosEntry_14076F030 tEos;        // 0x90
    void** ppEncodings;             // 0xA8
    void** ppEncodingsEnd;          // 0xB0

    __forceinline Track_14076F030(Segment_14076F030* pOwner, long long nStart, long long nSize)
        : pVtbl(reinterpret_cast<const TrackVtbl_14076F030*>(g_0000000141668588)), pSegment(pOwner), nElementStart(nStart),
          nElementSize(nSize), ppEncodings(nullptr), ppEncodingsEnd(nullptr)
    {
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        void* const pMemory = Allocate(nSize);
        if (!pMemory)
            return nullptr;
        return pMemory;
    }
    static void operator delete(void* pMemory);
    __forceinline static long Create(Segment_14076F030* pSegment, const Info_14076F030& tInfo, long long nElementStart,
                                     long long nElementSize, Track_14076F030*& pResult)
    {
        if (pResult)
            return -1;
        Track_14076F030* const pTrack = new Track_14076F030(pSegment, nElementStart, nElementSize);
        if (!pTrack)
            return -1;
        const int nStatus = tInfo.Copy(pTrack->tInfo);
        if (nStatus)
        {
            pTrack->pVtbl->pfnDelete(pTrack, 1);
            return nStatus;
        }
        pResult = pTrack;
        return 0;
    }
    long ParseContentEncodingsEntry(long long nStart, long long nSize);   // 0x000000014076D4E0
};
struct VideoTrack_14076F030 : Track_14076F030
{
    static long Parse(Segment_14076F030* pSegment, const Info_14076F030& tInfo, long long nElementStart, long long nElementSize,
                      VideoTrack_14076F030*& pResult);   // 0x000000014076E3F0
};
struct AudioTrack_14076F030 : Track_14076F030
{
    static long Parse(Segment_14076F030* pSegment, const Info_14076F030& tInfo, long long nElementStart, long long nElementSize,
                      AudioTrack_14076F030*& pResult);   // 0x000000014076EAE0
};
long sub_140768AA0(IMkvReader* pReader, long long nPos, long long nSize, char*& pText);   // 0x0000000140768AA0
// libwebm's SafeArrayAlloc for bytes.
__forceinline unsigned char* SafeArrayAlloc(unsigned long long nCount, unsigned long long nElementSize)
{
    if (nCount == 0 || nElementSize == 0)
        return nullptr;
    const unsigned long long nBytes = nCount * nElementSize;
    if (nBytes > 0x80000000ULL)
        return nullptr;
    void* const pMemory = Allocate(nBytes);
    if (!pMemory)
        return nullptr;
    return static_cast<unsigned char*>(pMemory);
}
__forceinline void DeleteArray(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
// libwebm's Tracks.
struct Tracks_14076F030
{
    Segment_14076F030* pSegment;    // 0x00
    char aPad08[0x20];
    Track_14076F030** ppTracks;     // 0x28
    Track_14076F030** ppTracksEnd;  // 0x30

    __forceinline const Track_14076F030* GetTrackByNumber(long nNumber) const
    {
        if (nNumber < 0)
            return nullptr;
        Track_14076F030** i = ppTracks;
        Track_14076F030** const j = ppTracksEnd;
        while (i != j)
        {
            Track_14076F030* const pTrack = *i++;
            if (!pTrack)
                continue;
            if (nNumber == pTrack->tInfo.nNumber)
                return pTrack;
        }
        return nullptr;
    }
    long ParseTrackEntry(long long nTrackStart, long long nTrackSize, long long nElementStart, long long nElementSize,
                         Track_14076F030*& pResult) const;
};

// Reads one track entry and makes its video, audio or plain track.
// 0x000000014076F030
long Tracks_14076F030::ParseTrackEntry(long long nTrackStart, long long nTrackSize, long long nElementStart, long long nElementSize,
                                       Track_14076F030*& pResult) const
{
    if (pResult)
        return -1;
    IMkvReader* const pReader = pSegment->pReader;
    long long nPos = nTrackStart;
    const long long nStop = nTrackStart + nTrackSize;
    Info_14076F030 tInfo;
    tInfo.nType = 0;
    tInfo.nNumber = 0;
    tInfo.nUid = 0;
    tInfo.nDefaultDuration = 0;
    Settings_14076F030 v;
    v.nStart = -1;
    v.nSize = -1;
    Settings_14076F030 a;
    a.nStart = -1;
    a.nSize = -1;
    Settings_14076F030 e;
    e.nStart = -1;
    e.nSize = -1;
    long long nLacing = 1;
    while (nPos < nStop)
    {
        long long nId, nSize;
        const long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nSize);
        if (nStatus < 0)
            return nStatus;
        if (nSize < 0)
            return -2;
        const long long nStart = nPos;
        if (nId == 0xE0)
        {
            v.nStart = nStart;
            v.nSize = nSize;
        }
        else if (nId == 0xE1)
        {
            a.nStart = nStart;
            a.nSize = nSize;
        }
        else if (nId == 0x6D80)
        {
            e.nStart = nStart;
            e.nSize = nSize;
        }
        else if (nId == 0x73C5)
        {
            if (nSize > 8)
                return -2;
            unsigned long long nUid = 0;
            tInfo.nUid = nUid;
            long long nAt = nStart;
            const long long nEnd = nStart + nSize;
            while (nAt != nEnd)
            {
                unsigned char nByte;
                const int nStatus = pReader->Read(nAt, 1, &nByte);
                if (nStatus)
                    return nStatus;
                nUid = (nUid << 8) | nByte;
                tInfo.nUid = nUid;
                ++nAt;
            }
        }
        else if (nId == 0xD7)
        {
            const long long nNumber = UnserializeUInt(pReader, nPos, nSize);
            if (nNumber <= 0 || nNumber > 127)
                return -2;
            tInfo.nNumber = static_cast<long>(nNumber);
        }
        else if (nId == 0x83)
        {
            const long long nType = UnserializeUInt(pReader, nPos, nSize);
            if (nType <= 0 || nType > 254)
                return -2;
            tInfo.nType = static_cast<long>(nType);
        }
        else if (nId == 0x536E)
        {
            const long nStatus = sub_140768AA0(pReader, nPos, nSize, tInfo.pName);
            if (nStatus)
                return nStatus;
        }
        else if (nId == 0x22B59C)
        {
            const long nStatus = sub_140768AA0(pReader, nPos, nSize, tInfo.pLanguage);
            if (nStatus)
                return nStatus;
        }
        else if (nId == 0x23E383)
        {
            const long long nDuration = UnserializeUInt(pReader, nPos, nSize);
            if (nDuration < 0)
                return -2;
            tInfo.nDefaultDuration = static_cast<unsigned long long>(nDuration);
        }
        else if (nId == 0x86)
        {
            const long nStatus = sub_140768AA0(pReader, nPos, nSize, tInfo.pCodecId);
            if (nStatus)
                return nStatus;
        }
        else if (nId == 0x9C)
        {
            nLacing = UnserializeUInt(pReader, nPos, nSize);
            if (nLacing < 0 || nLacing > 1)
                return -2;
        }
        else if (nId == 0x63A2)
        {
            DeleteArray(tInfo.pCodecPrivate);
            tInfo.pCodecPrivate = nullptr;
            tInfo.nCodecPrivateSize = 0;
            const unsigned long long nLength = static_cast<unsigned long long>(nSize);
            if (nLength)
            {
                unsigned char* const pBuffer = SafeArrayAlloc(1, nLength);
                if (!pBuffer)
                    return -1;
                const int nStatus = pReader->Read(nPos, static_cast<long>(nLength), pBuffer);
                if (nStatus)
                {
                    GetAllocator()->Free(pBuffer);
                    return nStatus;
                }
                tInfo.pCodecPrivate = pBuffer;
                tInfo.nCodecPrivateSize = nLength;
            }
        }
        else if (nId == 0x258688)
        {
            const long nStatus = sub_140768AA0(pReader, nPos, nSize, tInfo.pCodecName);
            if (nStatus)
                return nStatus;
        }
        else if (nId == 0x56AA)
        {
            tInfo.nCodecDelay = UnserializeUInt(pReader, nPos, nSize);
        }
        else if (nId == 0x56BB)
        {
            tInfo.nSeekPreRoll = UnserializeUInt(pReader, nPos, nSize);
        }
        nPos += nSize;
        if (nPos > nStop)
            return -2;
    }
    if (nPos != nStop)
        return -2;
    if (tInfo.nNumber <= 0)
        return -2;
    if (GetTrackByNumber(tInfo.nNumber))
        return -2;
    if (tInfo.nType <= 0)
        return -2;
    tInfo.bLacing = nLacing > 0;
    if (tInfo.nType == 1)
    {
        if (v.nStart < 0)
            return -2;
        if (a.nStart >= 0)
            return -2;
        tInfo.tSettings = v;
        VideoTrack_14076F030* pTrack = nullptr;
        const long nStatus = VideoTrack_14076F030::Parse(pSegment, tInfo, nElementStart, nElementSize, pTrack);
        if (nStatus)
            return nStatus;
        pResult = pTrack;
        if (e.nStart >= 0)
            pResult->ParseContentEncodingsEntry(e.nStart, e.nSize);
    }
    else if (tInfo.nType == 2)
    {
        if (a.nStart < 0)
            return -2;
        if (v.nStart >= 0)
            return -2;
        tInfo.tSettings = a;
        AudioTrack_14076F030* pTrack = nullptr;
        const long nStatus = AudioTrack_14076F030::Parse(pSegment, tInfo, nElementStart, nElementSize, pTrack);
        if (nStatus)
            return nStatus;
        pResult = pTrack;
        if (e.nStart >= 0)
            pResult->ParseContentEncodingsEntry(e.nStart, e.nSize);
    }
    else
    {
        if (a.nStart >= 0)
            return -2;
        if (v.nStart >= 0)
            return -2;
        if (tInfo.nType == 0x21 && e.nStart >= 0)
            return -2;
        tInfo.tSettings.nStart = -1;
        tInfo.tSettings.nSize = 0;
        Track_14076F030* pTrack = nullptr;
        const long nStatus = Track_14076F030::Create(pSegment, tInfo, nElementStart, nElementSize, pTrack);
        if (nStatus)
            return nStatus;
        pResult = pTrack;
    }
    return 0;
}
