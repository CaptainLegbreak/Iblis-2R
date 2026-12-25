struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
class IMkvReader;
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct Element_1407716E0;
void* sub_00000001407716E0(Element_1407716E0* pArray);   // 0x00000001407716E0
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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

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

// libwebm's ParseElementHeader: reads an element's id and size at nPos and moves nPos to its data.
__forceinline long ParseElementHeader(IMkvReader* pReader, long long& nPos, long long nStop, long long& nId, long long& nSize)
{
    long nLength;
    nId = sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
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

struct Edition
{
    void* pItems;           // 0x00
    int nItemsSize;         // 0x08
    int nItemsCount;        // 0x0C

    __forceinline Edition() { sub_00000001402DCFB0(this); }
    ~Edition();
    __forceinline void Init()
    {
        pItems = nullptr;
        nItemsSize = 0;
        nItemsCount = 0;
    }
    __forceinline void ShallowCopy(Edition& t) const
    {
        t.pItems = pItems;
        t.nItemsSize = nItemsSize;
        t.nItemsCount = nItemsCount;
    }
    static void* operator new[](unsigned long long nSize) noexcept
    {
        IAllocator* pAllocator = GetAllocator();
        if (nSize == 0)
            nSize = 1;
        return pAllocator->Alloc(nSize, 16);
    }
    static void operator delete[](void* pMemory);
    long ParseAtom(IMkvReader* pReader, long long nPos, long long nSize);   // 0x000000014076B4E0
    __forceinline long Parse(IMkvReader* pReader, long long nPos, long long nSize)
    {
        const long long nStop = nPos + nSize;
        while (nPos < nStop)
        {
            long long nId, nElementSize;
            long nStatus = ParseElementHeader(pReader, nPos, nStop, nId, nElementSize);
            if (nStatus < 0)
                return nStatus;
            if (nElementSize == 0)
                continue;
            if (nId == 0xB6)
            {
                nStatus = ParseAtom(pReader, nPos, nElementSize);
                if (nStatus < 0)
                    return nStatus;
            }
            nPos += nElementSize;
            if (nPos > nStop)
                return -2;
        }
        if (nPos != nStop)
            return -2;
        return 0;
    }
};
struct Segment_14076B0E0
{
    IMkvReader* pReader;    // 0x00
};
// libwebm's Chapters.
struct Chapters
{
    Segment_14076B0E0* pSegment;   // 0x00
    char aPad08[0x20];
    Edition* pItems;             // 0x28
    int nItemsSize;         // 0x30
    int nItemsCount;        // 0x34

    // Makes room for one more; answers false when the memory ran out.
    __forceinline bool Expand()
    {
        if (nItemsSize > nItemsCount)
            return true;
        const int nSize = nItemsSize == 0 ? 1 : 2 * nItemsSize;
        Edition* const pNew = new Edition[nSize];
        if (!pNew)
            return false;
        for (int i = 0; i < nItemsCount; ++i)
            pItems[i].ShallowCopy(pNew[i]);
        if (pItems)
            sub_00000001407716E0(reinterpret_cast<Element_1407716E0*>(pItems));
        pItems = pNew;
        nItemsSize = nSize;
        return true;
    }
    long ParseEdition(long long nPos, long long nSize);
};

// Adds one more element to the list and parses it.
// 0x000000014076B0E0
long Chapters::ParseEdition(long long nPos, long long nSize)
{
    if (!Expand())
        return -1;
    Edition& tItem = pItems[nItemsCount++];
    tItem.Init();
    return tItem.Parse(pSegment->pReader, nPos, nSize);
}
