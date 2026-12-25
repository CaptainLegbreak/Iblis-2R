class IMkvReader;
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
__forceinline void* Allocate(unsigned long long nSize)
{
    IAllocator* pAllocator = GetAllocator();
    if (nSize == 0)
        nSize = 1;
    return pAllocator->Alloc(nSize, 16);
}


struct Element_140771770;
void* sub_0000000140771770(Element_140771770* pArray);   // 0x0000000140771770
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

// libwebm's Atom: one chapter.
struct Atom_14076B4E0
{
    char* pStringUid;
    unsigned long long nUid;
    long long nStartTimecode;
    long long nStopTimecode;
    void* pDisplays;
    int nDisplaysSize;
    int nDisplaysCount;

    __forceinline Atom_14076B4E0() { sub_00000001402DCFB0(this); }
    ~Atom_14076B4E0();
    __forceinline void Init()
    {
        pStringUid = nullptr;
        nUid = 0;
        nStartTimecode = -1;
        nStopTimecode = -1;
        pDisplays = nullptr;
        nDisplaysSize = 0;
        nDisplaysCount = 0;
    }
    __forceinline void ShallowCopy(Atom_14076B4E0& t) const
    {
        t.pStringUid = pStringUid;
        t.nUid = nUid;
        t.nStartTimecode = nStartTimecode;
        t.nStopTimecode = nStopTimecode;
        t.pDisplays = pDisplays;
        t.nDisplaysSize = nDisplaysSize;
        t.nDisplaysCount = nDisplaysCount;
    }
    static void* operator new[](unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete[](void* pMemory);
    long Parse(IMkvReader* pReader, long long nPos, long long nSize);   // 0x000000014076B6B0
};
// libwebm's Edition.
struct Edition_14076B4E0
{
    Atom_14076B4E0* pItems;
    int nItemsSize;
    int nItemsCount;

    // Makes room for one more; answers false when the memory ran out.
    __forceinline bool Expand()
    {
        if (nItemsSize > nItemsCount)
            return true;
        const int nSize = nItemsSize == 0 ? 1 : 2 * nItemsSize;
        Atom_14076B4E0* const pNew = new Atom_14076B4E0[nSize];
        if (!pNew)
            return false;
        for (int i = 0; i < nItemsCount; ++i)
            pItems[i].ShallowCopy(pNew[i]);
        if (pItems)
            sub_0000000140771770(reinterpret_cast<Element_140771770*>(pItems));
        pItems = pNew;
        nItemsSize = nSize;
        return true;
    }
    long ParseAtom(IMkvReader* pReader, long long nPos, long long nSize);
};

// Adds one more to the list and parses it.
// 0x000000014076B4E0
long Edition_14076B4E0::ParseAtom(IMkvReader* pReader, long long nPos, long long nSize)
{
    if (!Expand())
        return -1;
    Atom_14076B4E0& tItem = pItems[nItemsCount++];
    tItem.Init();
    return tItem.Parse(pReader, nPos, nSize);
}
