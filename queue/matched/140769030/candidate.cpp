// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Segment::~Segment.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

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


struct Cluster_1407704E0;
void* sub_00000001407704E0(Cluster_1407704E0* pThis);   // 0x00000001407704E0
struct Element_1407716E0;
void* sub_00000001407716E0(Element_1407716E0* pArray);   // 0x00000001407716E0
struct Records_14076B340
{
    void sub_000000014076B340();   // 0x000000014076B340
};
__forceinline void DeleteArray(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
struct Segment_140769030;
struct Cluster_140769030
{
    Segment_140769030* pSegment;    // 0x00
    char aPad08[0x38];

    __forceinline ~Cluster_140769030() { sub_00000001407704E0(reinterpret_cast<Cluster_1407704E0*>(this)); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct SeekHead_140769030
{
    char aPad00[0x28];
    void* pEntries;                 // 0x28
    int nEntries;                   // 0x30
    void* pVoids;                   // 0x38
    int nVoids;                     // 0x40

    __forceinline ~SeekHead_140769030()
    {
        DeleteArray(pEntries);
        DeleteArray(pVoids);
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct SegmentInfo_140769030
{
    char aPad00[0x38];
    char* pMuxingApp;               // 0x38
    char* pWritingApp;              // 0x40
    char* pTitle;                   // 0x48

    __forceinline ~SegmentInfo_140769030()
    {
        DeleteArray(pMuxingApp);
        pMuxingApp = nullptr;
        DeleteArray(pWritingApp);
        pWritingApp = nullptr;
        DeleteArray(pTitle);
        pTitle = nullptr;
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct Track_140769030
{
    virtual void* Destroy(unsigned int nFlags) = 0;
};
struct Tracks_140769030
{
    char aPad00[0x28];
    Track_140769030** ppEntries;    // 0x28
    Track_140769030** ppEntriesEnd; // 0x30

    __forceinline ~Tracks_140769030()
    {
        Track_140769030** i = ppEntries;
        Track_140769030** const j = ppEntriesEnd;
        while (i != j)
        {
            Track_140769030* const pTrack = *i++;
            if (pTrack)
                pTrack->Destroy(1);
        }
        DeleteArray(ppEntries);
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct CuePoint_140769030
{
    char aPad00[0x20];
    void* pTrackPositions;          // 0x20

    __forceinline ~CuePoint_140769030() { DeleteArray(pTrackPositions); }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct Cues_140769030
{
    char aPad00[0x28];
    CuePoint_140769030** ppCuePoints; // 0x28
    long nCount;                    // 0x30
    long nPreloadCount;             // 0x34

    __forceinline ~Cues_140769030()
    {
        const long n = nCount + nPreloadCount;
        CuePoint_140769030** p = ppCuePoints;
        CuePoint_140769030** const q = p + n;
        while (p != q)
        {
            CuePoint_140769030* const pCP = *p++;
            delete pCP;
        }
        DeleteArray(ppCuePoints);
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct Edition_140769030
{
    char aPad00[0x10];
};
struct Chapters_140769030
{
    char aPad00[0x28];
    Edition_140769030* pEditions;   // 0x28
    int nEditionsSize;              // 0x30
    int nEditionsCount;             // 0x34

    __forceinline ~Chapters_140769030()
    {
        while (nEditionsCount > 0)
        {
            Edition_140769030& e = pEditions[--nEditionsCount];
            reinterpret_cast<Records_14076B340&>(e).sub_000000014076B340();
        }
        if (pEditions)
            sub_00000001407716E0(reinterpret_cast<Element_1407716E0*>(pEditions));
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct SimpleTag_140769030
{
    char* pName;                    // 0x00
    char* pText;                    // 0x08

    __forceinline void Clear()
    {
        DeleteArray(pName);
        pName = nullptr;
        DeleteArray(pText);
        pText = nullptr;
    }
};
struct Tag_140769030
{
    SimpleTag_140769030* pSimpleTags; // 0x00
    int nSimpleTagsSize;            // 0x08
    int nSimpleTagsCount;           // 0x0C

    __forceinline void Clear()
    {
        while (nSimpleTagsCount > 0)
        {
            SimpleTag_140769030& d = pSimpleTags[--nSimpleTagsCount];
            d.Clear();
        }
        if (pSimpleTags)
            sub_00000001407716E0(reinterpret_cast<Element_1407716E0*>(pSimpleTags));
        pSimpleTags = nullptr;
        nSimpleTagsSize = 0;
    }
};
struct Tags_140769030
{
    char aPad00[0x28];
    Tag_140769030* pTags;           // 0x28
    int nTagsSize;                  // 0x30
    int nTagsCount;                 // 0x34

    __forceinline ~Tags_140769030()
    {
        while (nTagsCount > 0)
        {
            Tag_140769030& t = pTags[--nTagsCount];
            t.Clear();
        }
        if (pTags)
            sub_00000001407716E0(reinterpret_cast<Element_1407716E0*>(pTags));
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
struct Segment_140769030
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
    Cluster_140769030 tEos;         // 0x20
    long long nPos;                 // 0x60
    Cluster_140769030* pUnknownSize; // 0x68
    SeekHead_140769030* pSeekHead;  // 0x70
    SegmentInfo_140769030* pInfo;   // 0x78
    Tracks_140769030* pTracks;      // 0x80
    Cues_140769030* pCues;          // 0x88
    Chapters_140769030* pChapters;  // 0x90
    Tags_140769030* pTags;          // 0x98
    Cluster_140769030** ppClusters; // 0xA0
    long nClusterCount;             // 0xA8
    long nClusterPreloadCount;      // 0xAC
    long nClusterSize;              // 0xB0

    ~Segment_140769030();
};

// 0x0000000140769030
Segment_140769030::~Segment_140769030()
{
    const long count = nClusterCount + nClusterPreloadCount;
    Cluster_140769030** i = ppClusters;
    Cluster_140769030** j = ppClusters + count;
    while (i != j)
    {
        Cluster_140769030* const p = *i++;
        delete p;
    }
    DeleteArray(ppClusters);
    delete pTracks;
    delete pInfo;
    delete pCues;
    delete pChapters;
    delete pTags;
    delete pSeekHead;
}
