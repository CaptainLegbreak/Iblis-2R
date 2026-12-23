struct Cluster_1407E08E0;
struct Block_140CA7370
{
    char unk0x00[0x10];
    long long m_track;                      // 0x10

    long long GetTrackNumber() const { return m_track; }
};

struct BlockEntry_140CA7370
{
    virtual void Slot0();
    virtual const Block_140CA7370* GetBlock() const;   // 0x08
    virtual int GetKind() const;                        // 0x10
    Cluster_1407E08E0* m_pCluster;          // 0x08
    int m_index;                            // 0x10

    bool EOS() const { return GetKind() == 0; }
    int GetIndex() const { return m_index; }
};

struct Cluster_1407E08E0
{
    void* m_pSegment;                       // 0x00
    char unk0x08[0x28];
    BlockEntry_140CA7370** m_entries;       // 0x30
    int m_entries_size;                     // 0x38
    int m_entries_count;                    // 0x3C

    bool EOS() const { return m_pSegment == nullptr; }
    int GetFirst(const BlockEntry_140CA7370*& pFirst, long& len) const;
    int GetNext(const BlockEntry_140CA7370* pCurr, const BlockEntry_140CA7370*& pNext) const;
};

int sub_00000001407E0CB0(const Cluster_1407E08E0* pThis, long long& pos, long& len);   // 0x00000001407E0CB0
struct Segment_1407DBF70;
const Cluster_1407E08E0* sub_00000001407DBF70(Segment_1407DBF70* pThis, const Cluster_1407E08E0* pCurr);   // 0x00000001407DBF70
struct Layout_1407E2740;
long long sub_00000001407E2740(Layout_1407E2740* pLayout, Cluster_1407E08E0* pSource);   // 0x00000001407E2740

// The two from mkvparser, inlined.
inline int Cluster_1407E08E0::GetFirst(const BlockEntry_140CA7370*& pFirst, long& len) const
{
    if (m_entries_count <= 0)
    {
        long long pos;
        const int status = sub_00000001407E0CB0(this, pos, len);
        if (status < 0)
        {
            pFirst = nullptr;
            return status;
        }
        if (m_entries_count <= 0)
        {
            pFirst = nullptr;
            return 0;
        }
    }
    pFirst = m_entries[0];
    return 0;
}

inline int Cluster_1407E08E0::GetNext(const BlockEntry_140CA7370* pCurr, const BlockEntry_140CA7370*& pNext) const
{
    unsigned long long idx = pCurr->GetIndex();
    ++idx;
    if (idx >= static_cast<unsigned long long>(m_entries_count))
    {
        long long pos;
        long len;
        const int status = sub_00000001407E0CB0(this, pos, len);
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
    pNext = m_entries[idx];
    return 0;
}

struct Audio_140CA7370
{
    char unk0x00[0xC];
    unsigned int nTrack;                    // 0x0C
};

extern Segment_1407DBF70* g_0000000141A45308;   // 0x0000000141A45308
extern bool g_0000000141A45330;   // 0x0000000141A45330
extern bool g_0000000141A45333;   // 0x0000000141A45333
extern Audio_140CA7370* g_0000000141A45380;   // 0x0000000141A45380
extern bool g_0000000141A453A0;   // 0x0000000141A453A0

// Where a track's reader stands in the movie file.
struct FramePosition_140CA7370
{
    const Cluster_1407E08E0* pCluster;      // 0x00
    const BlockEntry_140CA7370* pBlockEntry;    // 0x08
    const Block_140CA7370* pBlock;          // 0x10
    unsigned long long nTime;               // 0x18
};

// The image keeps GetFirst's length in the home slot of the first argument, which nothing else reads: hence the length by reference.
// Moves a track's position to its next block; false at the end of the file, on an error, or when the block lies past the time asked for.
// 0x0000000140CA7370
bool sub_0000000140CA7370(void* pUnused, int nTrack, long long nMaxTime, FramePosition_140CA7370* pPosition)
{
    if (g_0000000141A45330 || nTrack < 0)
        return false;
    const Cluster_1407E08E0* pCluster = pPosition->pCluster;
    const Block_140CA7370* pBlock = pPosition->pBlock;
    const BlockEntry_140CA7370* pBlockEntry = pPosition->pBlockEntry;
    unsigned long long nTime = pPosition->nTime;
    bool bEntryEos = false;
    do
    {
        int nStatus = 0;
        if (pBlockEntry == nullptr && !bEntryEos)
        {
            nStatus = pCluster->GetFirst(pBlockEntry, reinterpret_cast<long&>(pUnused));
        }
        else if (bEntryEos || pBlockEntry->EOS())
        {
            pCluster = sub_00000001407DBF70(g_0000000141A45308, pCluster);
            if (pCluster == nullptr || pCluster->EOS())
            {
                if (g_0000000141A453A0)
                {
                    g_0000000141A45333 = true;
                    return false;
                }
                g_0000000141A45330 = true;
                return false;
            }
            long len;
            nStatus = pCluster->GetFirst(pBlockEntry, len);
            bEntryEos = false;
        }
        else
        {
            nStatus = pCluster->GetNext(pBlockEntry, pBlockEntry);
            if (pBlockEntry == nullptr || pBlockEntry->EOS())
            {
                bEntryEos = true;
                continue;
            }
        }
        if (nStatus || pBlockEntry == nullptr)
            return false;
        pBlock = pBlockEntry->GetBlock();
        nTime = sub_00000001407E2740(reinterpret_cast<Layout_1407E2740*>(const_cast<Block_140CA7370*>(pBlock)), const_cast<Cluster_1407E08E0*>(pCluster));
        if (g_0000000141A45380 && pBlock->GetTrackNumber() == g_0000000141A45380->nTrack && nTime > static_cast<unsigned long long>(nMaxTime * 1000000))
            return false;
    } while (pBlock->GetTrackNumber() != nTrack || bEntryEos);
    pPosition->pCluster = pCluster;
    pPosition->pBlockEntry = pBlockEntry;
    pPosition->pBlock = pBlock;
    pPosition->nTime = nTime;
    return true;
}
