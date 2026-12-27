// libwebm (BSD-style licence, (c) The WebM project authors)'s mkvparser::Segment::AppendCluster: adds a cluster behind the loaded ones.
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


// new (nothrow): answers nothing when the memory ran out.
__forceinline void* AllocateOrNull(unsigned long long nSize)
{
    void* const p = Allocate(nSize);
    if (!p)
        return nullptr;
    return p;
}
struct nothrow_t {};
static const nothrow_t nothrow;
__forceinline void* operator new[](unsigned long long nSize, const nothrow_t&) noexcept
{
    return AllocateOrNull(nSize);
}
__forceinline void DeleteArray(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
struct Cluster_14076A5C0
{
    void* pSegment;                 // 0x00
    long long nElementStart;        // 0x08
    long nIndex;                    // 0x10
};
struct Segment_14076A5C0
{
    char aPad00[0xA0];
    Cluster_14076A5C0** ppClusters; // 0xA0
    long nClusterCount;             // 0xA8
    long nClusterPreloadCount;      // 0xAC
    long nClusterSize;              // 0xB0

    bool AppendCluster(Cluster_14076A5C0* pCluster);
};

// 0x000000014076A5C0
bool Segment_14076A5C0::AppendCluster(Cluster_14076A5C0* pCluster)
{
    if (pCluster == nullptr || pCluster->nIndex < 0)
        return false;
    const long count = nClusterCount + nClusterPreloadCount;
    long& size = nClusterSize;
    const long idx = pCluster->nIndex;
    if (size < count || idx != nClusterCount)
        return false;
    if (count >= size)
    {
        const long n = (size <= 0) ? 2048 : 2 * size;
        Cluster_14076A5C0** const qq = new (nothrow) Cluster_14076A5C0*[n];
        if (qq == nullptr)
            return false;
        Cluster_14076A5C0** q = qq;
        Cluster_14076A5C0** p = ppClusters;
        Cluster_14076A5C0** const pp = p + count;
        while (p != pp)
            *q++ = *p++;
        DeleteArray(ppClusters);
        ppClusters = qq;
        size = n;
    }
    if (nClusterPreloadCount > 0)
    {
        Cluster_14076A5C0** const p = ppClusters + nClusterCount;
        if (*p == nullptr || (*p)->nIndex >= 0)
            return false;
        Cluster_14076A5C0** q = p + nClusterPreloadCount;
        if (q >= (ppClusters + size))
            return false;
        for (;;)
        {
            Cluster_14076A5C0** const qq = q - 1;
            if ((*qq)->nIndex >= 0)
                return false;
            *q = *qq;
            q = qq;
            if (q == p)
                break;
        }
    }
    ppClusters[idx] = pCluster;
    ++nClusterCount;
    return true;
}
