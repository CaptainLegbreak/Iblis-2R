class IMkvReader;
struct Stream_140768600;
long long sub_0000000140768600(Stream_140768600* pReader, long long nPos, int* pLength);   // 0x0000000140768600
long long ReadUInt(IMkvReader* pReader, long long nPos, long& nLength);   // 0x00000001407684E0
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

__forceinline long long ReadID(IMkvReader* pReader, long long nPos, long& nLength)
{
    return sub_0000000140768600(reinterpret_cast<Stream_140768600*>(pReader), nPos, reinterpret_cast<int*>(&nLength));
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

struct Element_1407716E0;
void* sub_00000001407716E0(Element_1407716E0* pArray);   // 0x00000001407716E0
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

// libwebm's SimpleTag.
struct SimpleTag_14076BD50
{
    char* pTagName;
    char* pTagString;

    __forceinline SimpleTag_14076BD50() { sub_00000001402DCFB0(this); }
    ~SimpleTag_14076BD50();
    __forceinline void Init()
    {
        pTagName = nullptr;
        pTagString = nullptr;
    }
    __forceinline void ShallowCopy(SimpleTag_14076BD50& t) const
    {
        t.pTagName = pTagName;
        t.pTagString = pTagString;
    }
    static void* operator new[](unsigned long long nSize) noexcept { return Allocate(nSize); }
    static void operator delete[](void* pMemory);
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
            if (nId == 0x45A3)
            {
                nStatus = UnserializeString(pReader, nPos, nElementSize, pTagName);
                if (nStatus)
                    return nStatus;
            }
            else if (nId == 0x4487)
            {
                nStatus = UnserializeString(pReader, nPos, nElementSize, pTagString);
                if (nStatus)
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
// libwebm's Tag.
struct Tag_14076BD50
{
    SimpleTag_14076BD50* pItems;
    int nItemsSize;
    int nItemsCount;

    __forceinline void CopyAll(SimpleTag_14076BD50* pTo) { for (int i = 0; i < nItemsCount; ++i) pItems[i].ShallowCopy(pTo[i]); }
    // Makes room for one more; answers false when the memory ran out.
    __forceinline bool Expand()
    {
        if (nItemsSize > nItemsCount)
            return true;
        const int nSize = nItemsSize == 0 ? 1 : 2 * nItemsSize;
        SimpleTag_14076BD50* p = new SimpleTag_14076BD50[nSize]; SimpleTag_14076BD50*& pNew = p;
        if (!pNew)
            return false;
        CopyAll(pNew);
        if (pItems) sub_00000001407716E0(reinterpret_cast<Element_1407716E0*>(pItems));
        pItems = pNew;
        nItemsSize = nSize;
        return true;
    }
    long ParseSimpleTag(IMkvReader* pReader, long long nPos, long long nSize);
};

// Adds one more to the list and parses it.
// 0x000000014076BD50
long Tag_14076BD50::ParseSimpleTag(IMkvReader* pReader, long long nPos, long long nSize)
{
    
    if (!Expand())
        return -1;
    SimpleTag_14076BD50& tItem = pItems[nItemsCount++];
    tItem.Init();
    return tItem.Parse(pReader, nPos, nSize);
}
