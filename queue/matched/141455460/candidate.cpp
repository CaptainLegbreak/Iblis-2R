// 0x0000000141455460  constructor: copies the name into the object's string, makes a shared copy of a handle tree
// (control block and tree in one allocation from the shared allocator) and keeps the count; two flags start clear.

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Node_14145B0A0;

struct sub_0000000141455050
{
    Node_14145B0A0* pRoot;          // 0x00
    Node_14145B0A0* pLeftmost;      // 0x08
    Node_14145B0A0* pRightmost;     // 0x10
    char nUnknown18;                // 0x18
    unsigned long long nCount;      // 0x20

    sub_0000000141455050(const sub_0000000141455050& tOther);   // 0x0000000141455050
};

extern const char g_000000014170C000[];   // 0x000000014170C000

struct RefCountBase_141455460
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C

    RefCountBase_141455460(const void* pTable) : nUses(1), nWeaks(1)
    {
        pVtbl = pTable;
    }
};

struct SharedTree_141455460 : RefCountBase_141455460
{
    sub_0000000141455050 tTree;     // 0x10

    SharedTree_141455460(const sub_0000000141455050& tSource)
        : RefCountBase_141455460(g_000000014170C000), tTree(tSource)
    {
    }

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
    static void operator delete(void*) noexcept {}
};

struct Name_141455460
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Object_141455460
{
    String_1400357E0 tName;         // 0x00
    sub_0000000141455050* pTree;    // 0x28
    SharedTree_141455460* pShared;  // 0x30
    int nCount;                     // 0x38
    char aUnk3C[0x2C];
    bool bFirst;                    // 0x68
    char aUnk69[0x0F];
    bool bSecond;                   // 0x78
};

// 0x0000000141455460
Object_141455460* sub_0000000141455460(Object_141455460* pThis, const Name_141455460* pName, const sub_0000000141455050* pTree, int nCount)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> Object_141455460*
    {
        sub_000000014005CDB0(&pThis->tName, pName->pText, pName->nLength);
        SharedTree_141455460* pShared = new SharedTree_141455460(*pTree);
        pThis->pTree = &pShared->tTree;
        pThis->pShared = pShared;
        pThis->nCount = nCount;
        pThis->bFirst = false;
        pThis->bSecond = false;
        return pThis;
    }();
}
