struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
struct View_140CBC190
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};
String_140035890* sub_0000000140CBC190(String_140035890* pString, const View_140CBC190* pView);   // 0x0000000140CBC190

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// A string with a 40-byte local buffer.
struct Name_140CBBAD0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0x28];             // 0x18

    Name_140CBBAD0(const Name_140CBBAD0& tOther)
    {
        sub_0000000140CBC190((String_140035890*)this, (const View_140CBC190*)&tOther);
    }
    ~Name_140CBBAD0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Entry_140CBBAD0
{
    Name_140CBBAD0 tName;           // 0x00
    int nId;                        // 0x40
};

struct Node_140CBBAD0
{
    Node_140CBBAD0* pNext;          // 0x00
    Entry_140CBBAD0 tEntry;         // 0x08
};

struct Iterator_140CBBAD0
{
    Node_140CBBAD0* pNode;
    Node_140CBBAD0** ppBucket;
    Node_140CBBAD0** ppEnd;

    void Advance()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_140CBBAD0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            Advance();
        return *this;
    }
    bool operator!=(const Iterator_140CBBAD0& tOther) const { return pNode != tOther.pNode; }
    Entry_140CBBAD0& operator*() const { return pNode->tEntry; }
    Entry_140CBBAD0* operator->() const { return &pNode->tEntry; }
};

extern unsigned long long g_0000000141EAB008;   // 0x0000000141EAB008
extern Node_140CBBAD0** g_0000000141EAB010;     // 0x0000000141EAB010

static inline Iterator_140CBBAD0 Begin_140CBBAD0()
{
    Node_140CBBAD0** ppBuckets = g_0000000141EAB010;
    Node_140CBBAD0** ppEnd = ppBuckets + g_0000000141EAB008;
    if (!ppBuckets)
        return Iterator_140CBBAD0{ nullptr, ppEnd, ppEnd };
    Iterator_140CBBAD0 tIt{ *ppBuckets, ppBuckets, ppEnd };
    if (!tIt.pNode)
        tIt.Advance();
    return tIt;
}

// 0x0000000140CBBAD0
const char* sub_0000000140CBBAD0(void* pThis, int nId)
{
    for (Iterator_140CBBAD0 it = Begin_140CBBAD0(); it.pNode; ++it)
    {
        Entry_140CBBAD0 tEntry = *it;
        if (tEntry.nId == nId)
            return it->tName.pData;
    }
    return g_00000001415F6C40;
}
