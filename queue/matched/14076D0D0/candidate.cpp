// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Track::GetFirst: the first block of a track.
class IMkvReader
{
public:
    virtual int Read(long long nPos, long nLength, unsigned char* pBuffer) = 0;
    virtual int Length(long long* pTotal, long long* pAvailable) = 0;
};

struct Cluster_14076D0D0;
struct Cluster_14076F7C0;
int sub_000000014076FB90(const Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076FB90
struct Block_14076D0D0
{
    long long nStart;               // 0x00
    long long nSize;                // 0x08
    long long nTrack;               // 0x10
};
struct BlockEntry_14076D0D0
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual const Block_14076D0D0* GetBlock() const = 0;
    virtual int GetKind() const = 0;

    Cluster_14076D0D0* pCluster;    // 0x08
    long nIndex;                    // 0x10

    bool EOS() const { return GetKind() == 0; }
};
struct SegmentInfo_14076D0D0
{
    char aPad00[0x28];
    long long nTimecodeScale;       // 0x28
};
struct Segment_14076D0D0;
struct Cluster_14076D0D0
{
    Segment_14076D0D0* pSegment;    // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
    long long nPos;                 // 0x18
    long long nElementSize;         // 0x20
    long long nTimecode;            // 0x28
    BlockEntry_14076D0D0** pEntries;       // 0x30
    long nEntriesSize;              // 0x38
    long nEntriesCount;             // 0x3C

    long Parse(long long& pos, long& len) const { return sub_000000014076FB90(reinterpret_cast<const Cluster_14076F7C0*>(this), pos, len); }
    bool EOS() const { return pSegment == nullptr; }
    __forceinline long GetFirst(const BlockEntry_14076D0D0*& pFirst) const
    {
        if (nEntriesCount <= 0)
        {
            long long pos;
            long len;
            const long status = Parse(pos, len);
            if (status < 0)
            {
                pFirst = nullptr;
                return status;
            }
            if (nEntriesCount <= 0)
            {
                pFirst = nullptr;
                return 0;
            }
        }
        pFirst = pEntries[0];
        return 0;
    }
    __forceinline long GetNext(const BlockEntry_14076D0D0* pCurr, const BlockEntry_14076D0D0*& pNext) const
    {
        unsigned long long idx = pCurr->nIndex;
        ++idx;
        if (idx >= static_cast<unsigned long long>(nEntriesCount))
        {
            long long pos;
            long len;
            const long status = Parse(pos, len);
            if (status < 0)
            {
                pNext = nullptr;
                return status;
            }
            if (status > 0)
            {
                pNext = nullptr;
                return 0;
            }
        }
        pNext = pEntries[idx];
        return 0;
    }
};
struct Segment_14076D0D0
{
    IMkvReader* pReader;            // 0x00
    long long nElementStart;        // 0x08
    long long nStart;               // 0x10
    long long nSize;                // 0x18
    Cluster_14076D0D0 tEos;         // 0x20
    long long nPos;                 // 0x60
    char aPad68[0x10];
    SegmentInfo_14076D0D0* pInfo;   // 0x78
    char aPad80[0x20];
    Cluster_14076D0D0** ppClusters; // 0xA0
    long nClusterCount;             // 0xA8
    long nClusterPreloadCount;      // 0xAC
    long nClusterSize;              // 0xB0

    __forceinline const Cluster_14076D0D0* GetFirst() const
    {
        if ((ppClusters == nullptr) || (nClusterCount <= 0))
            return &tEos;
        Cluster_14076D0D0* const pCluster = ppClusters[0];
        return pCluster;
    }
    __forceinline bool DoneParsing() const
    {
        if (nSize < 0)
        {
            long long total, avail;
            const int status = pReader->Length(&total, &avail);
            if (status < 0)
                return true;
            if (total < 0)
                return false;
            return (nPos >= total);
        }
        const long long stop = nStart + nSize;
        return (nPos >= stop);
    }
};
struct Track_14076D0D0
{
    virtual void* Destroy(unsigned int nFlags);
    virtual bool VetEntry(const BlockEntry_14076D0D0* pEntry) const;

    Segment_14076D0D0* pSegment;    // 0x08
    long long nElementStart;        // 0x10
    long long nElementSize;         // 0x18
    long nType;                     // 0x20
    long nNumber;                   // 0x24
    char aPad28[0x68];
    char aEos[0x18];                // 0x90

    const BlockEntry_14076D0D0* GetEOS() const { return reinterpret_cast<const BlockEntry_14076D0D0*>(aEos); }
};
struct Segment_14076AE50;
const Cluster_14076F7C0* sub_000000014076AE50(Segment_14076AE50* pThis, const Cluster_14076F7C0* pCurr);   // 0x000000014076AE50
__forceinline const Cluster_14076D0D0* GetNext(Segment_14076D0D0* pSegment, const Cluster_14076D0D0* pCurr)
{
    return reinterpret_cast<const Cluster_14076D0D0*>(sub_000000014076AE50(reinterpret_cast<Segment_14076AE50*>(pSegment), reinterpret_cast<const Cluster_14076F7C0*>(pCurr)));
}

// 0x000000014076D0D0
long sub_14076D0D0(const Track_14076D0D0* pThis, const BlockEntry_14076D0D0*& pBlockEntry)
{
    const Cluster_14076D0D0* pCluster = pThis->pSegment->GetFirst();
    for (int i = 0;;)
    {
        if (pCluster == nullptr)
        {
            pBlockEntry = pThis->GetEOS();
            return 1;
        }
        if (pCluster->EOS())
        {
            if (pThis->pSegment->DoneParsing())
            {
                pBlockEntry = pThis->GetEOS();
                return 1;
            }
            pBlockEntry = nullptr;
            return -3;
        }
        long status = pCluster->GetFirst(pBlockEntry);
        if (status < 0)
            return status;
        if (pBlockEntry == nullptr)
        {
            pCluster = GetNext(pThis->pSegment, pCluster);
            continue;
        }
        for (;;)
        {
            const Block_14076D0D0* const pBlock = pBlockEntry->GetBlock();
            const long long tn = pBlock->nTrack;
            if ((tn == pThis->nNumber) && pThis->VetEntry(pBlockEntry))
                return 0;
            const BlockEntry_14076D0D0* pNextEntry;
            status = pCluster->GetNext(pBlockEntry, pNextEntry);
            if (status < 0)
                return status;
            if (pNextEntry == nullptr)
                break;
            pBlockEntry = pNextEntry;
        }
        ++i;
        if (i >= 100)
            break;
        pCluster = GetNext(pThis->pSegment, pCluster);
    }
    pBlockEntry = pThis->GetEOS();
    return 1;
}
