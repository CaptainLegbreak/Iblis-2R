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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
struct View_140C40EE0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};
String_1400357E0* sub_0000000140C40EE0(String_1400357E0* pString, const View_140C40EE0* pView);   // 0x0000000140C40EE0

extern const char g_0000000141568C30[];   // 0x0000000141568C30

// A string with a 40-byte local buffer.
struct Name_140C40820
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[0x28];             // 0x18

    Name_140C40820(const Name_140C40820& tOther)
    {
        sub_0000000140C40EE0((String_1400357E0*)this, (const View_140C40EE0*)&tOther);
    }
    ~Name_140C40820()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Entry_140C40820
{
    Name_140C40820 tName;           // 0x00
    int nId;                        // 0x40
};

struct Node_140C40820
{
    Node_140C40820* pNext;          // 0x00
    Entry_140C40820 tEntry;         // 0x08
};

struct Iterator_140C40820
{
    Node_140C40820* pNode;
    Node_140C40820** ppBucket;
    Node_140C40820** ppEnd;

    void Advance()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_140C40820& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            Advance();
        return *this;
    }
    bool operator!=(const Iterator_140C40820& tOther) const { return pNode != tOther.pNode; }
    Entry_140C40820& operator*() const { return pNode->tEntry; }
    Entry_140C40820* operator->() const { return &pNode->tEntry; }
};

extern unsigned long long g_0000000141DBBC30;   // 0x0000000141DBBC30
extern Node_140C40820** g_0000000141DBBC38;     // 0x0000000141DBBC38

static inline Iterator_140C40820 Begin_140C40820()
{
    Node_140C40820** ppBuckets = g_0000000141DBBC38;
    Node_140C40820** ppEnd = ppBuckets + g_0000000141DBBC30;
    if (!ppBuckets)
        return Iterator_140C40820{ nullptr, ppEnd, ppEnd };
    Iterator_140C40820 tIt{ *ppBuckets, ppBuckets, ppEnd };
    if (!tIt.pNode)
        tIt.Advance();
    return tIt;
}

// 0x0000000140C40820
const char* sub_0000000140C40820(void* pThis, int nId)
{
    for (Iterator_140C40820 it = Begin_140C40820(); it.pNode; ++it)
    {
        Entry_140C40820 tEntry = *it;
        if (tEntry.nId == nId)
            return it->tName.pData;
    }
    return g_0000000141568C30;
}
