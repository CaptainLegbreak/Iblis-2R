struct Cluster_14076F7C0;
struct Block_140C2B860
{
    char unk0x00[0x10];
    long long m_track;                      // 0x10

    long long GetTrackNumber() const { return m_track; }
};

struct BlockEntry_140C2B860
{
    virtual void Slot0();
    virtual const Block_140C2B860* GetBlock() const;   // 0x08
    virtual int GetKind() const;                        // 0x10
    Cluster_14076F7C0* m_pCluster;          // 0x08
    int m_index;                            // 0x10

    bool EOS() const { return GetKind() == 0; }
    int GetIndex() const { return m_index; }
};

struct Cluster_14076F7C0
{
    void* m_pSegment;                       // 0x00
    char unk0x08[0x28];
    BlockEntry_140C2B860** m_entries;       // 0x30
    int m_entries_size;                     // 0x38
    int m_entries_count;                    // 0x3C

    bool EOS() const { return m_pSegment == nullptr; }
    int GetFirst(const BlockEntry_140C2B860*& pFirst, long& len) const;
    int GetNext(const BlockEntry_140C2B860* pCurr, const BlockEntry_140C2B860*& pNext) const;
};

int sub_000000014076FB90(const Cluster_14076F7C0* pThis, long long& pos, long& len);   // 0x000000014076FB90
struct Segment_14076AE50;
const Cluster_14076F7C0* sub_000000014076AE50(Segment_14076AE50* pThis, const Cluster_14076F7C0* pCurr);   // 0x000000014076AE50
struct Layout_140771620;
long long sub_0000000140771620(Layout_140771620* pLayout, Cluster_14076F7C0* pSource);   // 0x0000000140771620

// The two from mkvparser, inlined.
inline int Cluster_14076F7C0::GetFirst(const BlockEntry_140C2B860*& pFirst, long& len) const
{
    if (m_entries_count <= 0)
    {
        long long pos;
        const int status = sub_000000014076FB90(this, pos, len);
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

inline int Cluster_14076F7C0::GetNext(const BlockEntry_140C2B860* pCurr, const BlockEntry_140C2B860*& pNext) const
{
    unsigned long long idx = pCurr->GetIndex();
    ++idx;
    if (idx >= static_cast<unsigned long long>(m_entries_count))
    {
        long long pos;
        long len;
        const int status = sub_000000014076FB90(this, pos, len);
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

struct Audio_140C2B860
{
    char unk0x00[0xC];
    unsigned int nTrack;                    // 0x0C
};

extern Segment_14076AE50* g_0000000141956118;   // 0x0000000141956118
extern bool g_0000000141956140;   // 0x0000000141956140
extern bool g_0000000141956143;   // 0x0000000141956143
extern Audio_140C2B860* g_0000000141956190;   // 0x0000000141956190
extern bool g_00000001419561B0;   // 0x00000001419561B0

// Where a track's reader stands in the movie file.
struct FramePosition_140C2B860
{
    const Cluster_14076F7C0* pCluster;      // 0x00
    const BlockEntry_140C2B860* pBlockEntry;    // 0x08
    const Block_140C2B860* pBlock;          // 0x10
    unsigned long long nTime;               // 0x18
};

// The image keeps GetFirst's length in the home slot of the first argument, which nothing else reads: hence the length by reference.
// Moves a track's position to its next block; false at the end of the file, on an error, or when the block lies past the time asked for.
// 0x0000000140C2B860
bool sub_0000000140C2B860(void* pUnused, int nTrack, long long nMaxTime, FramePosition_140C2B860* pPosition)
{
    if (g_0000000141956140 || nTrack < 0)
        return false;
    const Cluster_14076F7C0* pCluster = pPosition->pCluster;
    const Block_140C2B860* pBlock = pPosition->pBlock;
    const BlockEntry_140C2B860* pBlockEntry = pPosition->pBlockEntry;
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
            pCluster = sub_000000014076AE50(g_0000000141956118, pCluster);
            if (pCluster == nullptr || pCluster->EOS())
            {
                if (g_00000001419561B0)
                {
                    g_0000000141956143 = true;
                    return false;
                }
                g_0000000141956140 = true;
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
        nTime = sub_0000000140771620(reinterpret_cast<Layout_140771620*>(const_cast<Block_140C2B860*>(pBlock)), const_cast<Cluster_14076F7C0*>(pCluster));
        if (g_0000000141956190 && pBlock->GetTrackNumber() == g_0000000141956190->nTrack && nTime > static_cast<unsigned long long>(nMaxTime * 1000000))
            return false;
    } while (pBlock->GetTrackNumber() != nTrack || bEntryEos);
    pPosition->pCluster = pCluster;
    pPosition->pBlockEntry = pBlockEntry;
    pPosition->pBlock = pBlock;
    pPosition->nTime = nTime;
    return true;
}
