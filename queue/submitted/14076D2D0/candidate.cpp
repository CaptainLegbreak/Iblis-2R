// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Track::Seek: the first block of the last cluster that starts at or before a time.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

struct Cluster_14076F7C0;
long sub_000000014076F7C0(Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076F7C0
struct Layout_140771620;
long long sub_0000000140771620(Layout_140771620* pLayout, Cluster_14076F7C0* pSource);   // 0x0000000140771620
struct Cluster_14076D2D0;
int sub_000000014076FB90(const Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076FB90
struct Block_14076D2D0
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10

    __forceinline long long GetTime(const Cluster_14076D2D0* pCluster) const
    {
        return sub_0000000140771620((Layout_140771620*)this, (Cluster_14076F7C0*)pCluster);
    }
};
struct BlockEntry_14076D2D0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual const Block_14076D2D0* GetBlock() const = 0;
    virtual int GetKind() const = 0;

    Cluster_14076D2D0* pCluster;    // 0x08
    long nIndex;                    // 0x10

    bool EOS() const { return GetKind() == 0; }
};
struct SegmentInfo_14076D2D0
{
    char aPad00[0x28];
    long long nTimecodeScale;       // 0x28
};
struct Segment_14076D2D0;
struct Cluster_14076D2D0
{
    Segment_14076D2D0* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_14076D2D0** pEntries;       // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C

    __forceinline long long GetTimeCode() const
    {
        long long pos;
        long len;
        const long status = sub_000000014076F7C0((Cluster_14076F7C0*)this, pos, len);
        if (status < 0)
            return status;
        return nTimecode;
    }
    __forceinline long long GetTime() const;
};
struct Segment_14076D2D0
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
    Cluster_14076D2D0 tEos;         // 0x20
    long long nPos;                 // 0x60
    char aPad68[0x10];
    SegmentInfo_14076D2D0* pInfo;   // 0x78
    char aPad80[0x20];
    Cluster_14076D2D0** ppClusters; // 0xA0
    long nClusterCount;             // 0xA8
    long nClusterPreloadCount;      // 0xAC
    long nClusterSize;              // 0xB0
};
__forceinline long long Cluster_14076D2D0::GetTime() const
{
    const long long tc = GetTimeCode();
    if (tc < 0)
        return tc;
    const SegmentInfo_14076D2D0* const pInfo = pSegment->pInfo;
    const long long scale = pInfo->nTimecodeScale;
    const long long t = nTimecode * scale;
    return t;
}
struct Track_14076D2D0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual bool VetEntry(const BlockEntry_14076D2D0* pEntry) const;

    Segment_14076D2D0* pSegment;    // 0x08
    long long nElementStart;        // 0x10
    long long nElementSize;         // 0x18
    long nType;                     // 0x20
    long nNumber;                   // 0x24
    char aPad28[0x68];
    char aEos[0x18];                // 0x90

    const BlockEntry_14076D2D0* GetEOS() const { return reinterpret_cast<const BlockEntry_14076D2D0*>(aEos); }
};
long sub_000000014076D0D0(const Track_14076D2D0* pThis, const BlockEntry_14076D2D0*& pBlockEntry);   // 0x000000014076D0D0

__forceinline const BlockEntry_14076D2D0* GetEntry(const Cluster_14076D2D0* pThis, const Track_14076D2D0* pTrack, long long time_ns = -1)
{
    if (pThis->pSegment == nullptr)
        return pTrack->GetEOS();
    const BlockEntry_14076D2D0* pResult = pTrack->GetEOS();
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
        const BlockEntry_14076D2D0* const pEntry = pThis->pEntries[index];
        const Block_14076D2D0* const pBlock = pEntry->GetBlock();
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

// 0x000000014076D2D0
long sub_14076D2D0(const Track_14076D2D0* pThis, long long time_ns, const BlockEntry_14076D2D0*& pResult)
{
    const long status = sub_000000014076D0D0(pThis, pResult);
    if (status < 0)
        return status;
    if (pResult->EOS())
        return 0;
    const Cluster_14076D2D0* pCluster = pResult->pCluster;
    if (time_ns <= pResult->GetBlock()->GetTime(pCluster))
        return 0;
    Cluster_14076D2D0** const clusters = pThis->pSegment->ppClusters;
    const long count = pThis->pSegment->nClusterCount;
    Cluster_14076D2D0** const i = clusters + pCluster->nIndex;
    Cluster_14076D2D0** const j = clusters + count;
    Cluster_14076D2D0** hi = j;
    Cluster_14076D2D0** lo = i;
    while (lo < hi)
    {
        Cluster_14076D2D0** const mid = lo + (hi - lo) / 2;
        pCluster = *mid;
        const long long t = pCluster->GetTime();
        if (t <= time_ns)
            lo = mid + 1;
        else
            hi = mid;
    }
    while (lo > i)
    {
        pCluster = *--lo;
        pResult = GetEntry(pCluster, pThis);
        if ((pResult != nullptr) && !pResult->EOS())
            return 0;
    }
    pResult = pThis->GetEOS();
    return 0;
}
