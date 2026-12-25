// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Cluster::GetEntry: the last block of a track at or before a time.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

struct Cluster_14076F7C0;
struct Layout_140771620;
long long sub_0000000140771620(Layout_140771620* pLayout, Cluster_14076F7C0* pSource);   // 0x0000000140771620
struct Cluster_140770F10;
int sub_000000014076FB90(const Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076FB90
struct Block_140770F10
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10

    __forceinline long long GetTime(const Cluster_140770F10* pCluster) const
    {
        return sub_0000000140771620((Layout_140771620*)this, (Cluster_14076F7C0*)pCluster);
    }
};
struct BlockEntry_140770F10
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual const Block_140770F10* GetBlock() const = 0;
    virtual int GetKind() const = 0;

    Cluster_140770F10* pCluster;    // 0x08
    long nIndex;                    // 0x10

    bool EOS() const { return GetKind() == 0; }
};
struct SegmentInfo_140770F10
{
    char aPad00[0x28];
    long long nTimecodeScale;       // 0x28
};
struct Segment_140770F10;
struct Cluster_140770F10
{
    Segment_140770F10* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_140770F10** pEntries;       // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C
};
struct Segment_140770F10
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
    Cluster_140770F10 tEos;         // 0x20
    long long nPos;                 // 0x60
    char aPad68[0x10];
    SegmentInfo_140770F10* pInfo;   // 0x78
    char aPad80[0x20];
    Cluster_140770F10** ppClusters; // 0xA0
    long nClusterCount;             // 0xA8
    long nClusterPreloadCount;      // 0xAC
    long nClusterSize;              // 0xB0
};
struct Track_140770F10
{
    virtual void* Destroy(unsigned int nFlags);
    virtual bool VetEntry(const BlockEntry_140770F10* pEntry) const;

    Segment_140770F10* pSegment;    // 0x08
    long long nElementStart;        // 0x10
    long long nElementSize;         // 0x18
    long nType;                     // 0x20
    long nNumber;                   // 0x24
    char aPad28[0x68];
    char aEos[0x18];                // 0x90

    const BlockEntry_140770F10* GetEOS() const { return reinterpret_cast<const BlockEntry_140770F10*>(aEos); }
};

// 0x0000000140770F10
const BlockEntry_140770F10* sub_140770F10(const Cluster_140770F10* pThis, const Track_140770F10* pTrack, long long time_ns)
{
    if (pThis->pSegment == nullptr)
        return pTrack->GetEOS();
    const BlockEntry_140770F10* pResult = pTrack->GetEOS();
    long index = 0;
    for (;;)
    {
        if (index >= pThis->nEntriesCount)
        {
            long long pos;
            long len;
            const long status = sub_000000014076FB90(reinterpret_cast<const Cluster_14076F7C0*>(pThis), pos, len);
            if (status > 0)
                return pResult;
            if (status < 0)
                return nullptr;
        }
        const BlockEntry_140770F10* const pEntry = pThis->pEntries[index];
        const Block_140770F10* const pBlock = pEntry->GetBlock();
        if (pBlock->nTrack != pTrack->nNumber)
        {
            ++index;
            continue;
        }
        if (pTrack->VetEntry(pEntry))
        {
            if (time_ns < 0)
                return pEntry;
            const long long ns = pBlock->GetTime(pThis);
            if (ns > time_ns)
                return pResult;
            pResult = pEntry;
        }
        else if (time_ns >= 0)
        {
            const long long ns = pBlock->GetTime(pThis);
            if (ns > time_ns)
                return pResult;
        }
        ++index;
    }
}
