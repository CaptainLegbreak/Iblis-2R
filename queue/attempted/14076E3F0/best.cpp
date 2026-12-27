class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
struct Reader_1407687F0;
long long sub_00000001407687F0(Reader_1407687F0* pReader, long long nOffset, long long nBytes);   // 0x00000001407687F0
struct Stream_140768890;
int sub_0000000140768890(Stream_140768890* pStream, long long nOffset, unsigned long long nSize, double* pValue);   // 0x0000000140768890
long sub_0000000140768AA0(IMkvReader* pReader, long long nPos, long long nSize, char*& pText);   // 0x0000000140768AA0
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
__forceinline long UnserializeFloat(IMkvReader* pReader, long long nPos, long long nSize, double& fValue)
{
    return sub_0000000140768890(reinterpret_cast<Stream_140768890*>(pReader), nPos, nSize, &fValue);
}
__forceinline long UnserializeString(IMkvReader* pReader, long long nPos, long long nSize, char*& pText)
{
    return sub_0000000140768AA0(pReader, nPos, nSize, pText);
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

struct Buffer_140771880;
Buffer_140771880* sub_0000000140771880(Buffer_140771880* pBuffer);   // 0x0000000140771880
struct Colour_14076E3F0;
bool sub_000000014076DC60(IMkvReader* pReader, long long nStart, long long nSize, Colour_14076E3F0** ppColour);   // 0x000000014076DC60
struct Projection_14076E3F0;
bool sub_000000014076E080(IMkvReader* pReader, long long nStart, long long nSize, Projection_14076E3F0** ppProjection);   // 0x000000014076E080

struct Segment_14076E3F0
{
    IMkvReader* pReader;            // 0x00
};
// libwebm's Track::Info: what the file says of every kind of track.
struct Info_14076E3F0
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

    __forceinline Info_14076E3F0()
        : nUid(0), nDefaultDuration(0), nCodecDelay(0), nSeekPreRoll(0), pName(nullptr), pLanguage(nullptr), pCodecId(nullptr),
          pCodecName(nullptr), pCodecPrivate(nullptr), nCodecPrivateSize(0), bLacing(false)
    {
    }
    int Copy(Info_14076E3F0& tTarget) const;   // 0x000000014076CF80
};
extern const char g_0000000141668540[];   // 0x0000000141668540
extern const char g_0000000141668558[];   // 0x0000000141668558

struct Track_14076E3F0;
struct TrackVtbl_14076E3F0
{
    void* (*pfnDelete)(Track_14076E3F0* pThis, unsigned int nFlags);    // 0x00
};
// The entry that stands for the end of a track.
struct EosEntry_14076E3F0
{
    const void* pVtbl;              // 0x00
    void* pCluster;                 // 0x08
    long nIndex;                    // 0x10

    __forceinline EosEntry_14076E3F0() : pVtbl(g_0000000141668540), pCluster(nullptr), nIndex(static_cast<long>(0x80000000)) {}
};
// libwebm's VideoTrack.
struct Track_14076E3F0
{
    const TrackVtbl_14076E3F0* pVtbl;   // 0x00
    Segment_14076E3F0* pSegment;    // 0x08
    long long nElementStart;        // 0x10
    long long nElementSize;         // 0x18
    Info_14076E3F0 tInfo;           // 0x20
    EosEntry_14076E3F0 tEos;        // 0x90
    void** ppEncodings;             // 0xA8
    void** ppEncodingsEnd;          // 0xB0
    long long nWidth;               // 0xB8
    long long nHeight;              // 0xC0
    long long nDisplayWidth;        // 0xC8
    long long nDisplayHeight;       // 0xD0
    long long nDisplayUnit;         // 0xD8
    long long nStereoMode;          // 0xE0
    char* pColourSpace;             // 0xE8
    double fRate;                   // 0xF0
    Colour_14076E3F0* pColour;      // 0xF8
    Projection_14076E3F0* pProjection;     // 0x100

    __forceinline Track_14076E3F0(Segment_14076E3F0* pOwner, long long nStart, long long nSize)
        : pSegment(pOwner), nElementStart(nStart),
          nElementSize(nSize), ppEncodings(nullptr), ppEncodingsEnd(nullptr),
          pColourSpace(nullptr), pColour(nullptr), pProjection(nullptr)
    {
        pVtbl = reinterpret_cast<const TrackVtbl_14076E3F0*>(g_0000000141668558);
    }
    static void* operator new(unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete(void* pMemory);
    static long Parse(Segment_14076E3F0* pSegment, const Info_14076E3F0& tInfo, long long nElementStart, long long nElementSize,
                      Track_14076E3F0*& pResult);
};

// std::auto_ptr's part that is used here.
struct Holder_14076E3F0
{
    Projection_14076E3F0* p;

    __forceinline Holder_14076E3F0() : p(nullptr) {}
    __forceinline ~Holder_14076E3F0()
    {
        if (p)
            sub_0000000140771880(reinterpret_cast<Buffer_140771880*>(p));
    }
    __forceinline void Reset(Projection_14076E3F0* pNew)
    {
        Projection_14076E3F0* const pOld = p;
        p = pNew;
        if (pOld)
            sub_0000000140771880(reinterpret_cast<Buffer_140771880*>(pOld));
    }
    __forceinline Projection_14076E3F0* Release()
    {
        Projection_14076E3F0* const pObject = p;
        p = nullptr;
        return pObject;
    }
};

static const double kZero = 0.0;
__forceinline double Zero() { return 0.0; }
// Makes a video track from its description and its settings.
// 0x000000014076E3F0
long Track_14076E3F0::Parse(Segment_14076E3F0* pSegment, const Info_14076E3F0& tInfo, long long nElementStart, long long nElementSize,
                     Track_14076E3F0*& pResult)
{
    if (pResult)
        return -1;
    if (tInfo.nType != 1)
        return -1;
    long long nWidth = 0;
    long long nHeight = 0;
    long long nDisplayWidth = 0;
    long long nDisplayHeight = 0;
    long long nDisplayUnit = 0;
    long long nStereoMode = 0;
    double fRate = 0.0; double fRead = 0.0; const double& fMin = 0.0;
    char* pColourSpace = nullptr;
    
    IMkvReader* const pReader = pSegment->pReader;
    long long nPos = tInfo.nSettingsStart;
    const long long nStop = nPos + tInfo.nSettingsSize;
    Colour_14076E3F0* pColour = nullptr;
    Holder_14076E3F0 tProjection;
    
    while (nPos < nStop)
    {
        long long nId, nChildSize;
        long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nChildSize);
        if (nStatus < 0)
            return nStatus;
        if (nId == 0xB0)
        {
            nWidth = UnserializeUInt(pReader, nPos, nChildSize);
            if (nWidth <= 0)
                return -2;
        }
        else if (nId == 0xBA)
        {
            nHeight = UnserializeUInt(pReader, nPos, nChildSize);
            if (nHeight <= 0)
                return -2;
        }
        else if (nId == 0x54B0)
        {
            nDisplayWidth = UnserializeUInt(pReader, nPos, nChildSize);
            if (nDisplayWidth <= 0)
                return -2;
        }
        else if (nId == 0x54BA)
        {
            nDisplayHeight = UnserializeUInt(pReader, nPos, nChildSize);
            if (nDisplayHeight <= 0)
                return -2;
        }
        else if (nId == 0x54B2)
        {
            nDisplayUnit = UnserializeUInt(pReader, nPos, nChildSize);
            if (nDisplayUnit < 0)
                return -2;
        }
        else if (nId == 0x53B8)
        {
            nStereoMode = UnserializeUInt(pReader, nPos, nChildSize);
            if (nStereoMode < 0)
                return -2;
        }
        else if (nId == 0x2383E3)
        {
            const long nParsed = UnserializeFloat(pReader, nPos, nChildSize, fRead);
            if (nParsed < 0)
                return nParsed;
            const double& f = fRead; fRate = f;
            if (fRate <= 0)
                return -2;
        }
        else if (nId == 0x55B0)
        {
            if (!sub_000000014076DC60(pReader, nPos, nChildSize, &pColour))
                return -2;
        }
        else if (nId == 0x7670)
        {
            Projection_14076E3F0* pNew = nullptr;
            if (!sub_000000014076E080(pReader, nPos, nChildSize, &pNew))
                return -2;
            tProjection.Reset(pNew);
        }
        else if (nId == 0x2EB524)
        {
            const long nParsed = UnserializeString(pReader, nPos, nChildSize, pColourSpace);
            if (nParsed < 0)
                return nParsed;
        }
        nPos += nChildSize;
        if (nPos > nStop)
            return -2;
    }
    char* const pColourSpaceNow = pColourSpace;
    Colour_14076E3F0* const pColourNow = pColour;
    if (nPos != nStop)
        return -2;
    Track_14076E3F0* const pTrack = new Track_14076E3F0(pSegment, nElementStart, nElementSize);
    if (!pTrack)
        return -1;
    const int nStatus = tInfo.Copy(pTrack->tInfo);
    if (nStatus)
    {
        pTrack->pVtbl->pfnDelete(pTrack, 1);
        return nStatus;
    }
    pTrack->nWidth = nWidth;
    pTrack->nHeight = nHeight;
    pTrack->nDisplayWidth = nDisplayWidth;
    pTrack->nDisplayHeight = nDisplayHeight;
    pTrack->nDisplayUnit = nDisplayUnit;
    pTrack->nStereoMode = nStereoMode;
    pTrack->fRate = fRate;
    pTrack->pColour = pColourNow;
    pTrack->pColourSpace = pColourSpaceNow;
    pResult = pTrack;
    pTrack->pProjection = tProjection.Release();
    return 0;
}
