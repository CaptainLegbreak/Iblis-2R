// 0x00000001414E3A90  constructor: copies the name into the object's string, makes a shared copy of a handle tree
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

extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Node_1414E96D0;

struct sub_00000001414E3680
{
    Node_1414E96D0* pRoot;          // 0x00
    Node_1414E96D0* pLeftmost;      // 0x08
    Node_1414E96D0* pRightmost;     // 0x10
    char nUnknown18;                // 0x18
    unsigned long long nCount;      // 0x20

    sub_00000001414E3680(const sub_00000001414E3680& tOther);   // 0x00000001414E3680
};

extern const char g_00000001417F95D0[];   // 0x00000001417F95D0

struct RefCountBase_1414E3A90
{
    const void* pVtbl;              // 0x00
    long nUses;                     // 0x08
    long nWeaks;                    // 0x0C

    RefCountBase_1414E3A90(const void* pTable) : nUses(1), nWeaks(1)
    {
        pVtbl = pTable;
    }
};

struct SharedTree_1414E3A90 : RefCountBase_1414E3A90
{
    sub_00000001414E3680 tTree;     // 0x10

    SharedTree_1414E3A90(const sub_00000001414E3680& tSource)
        : RefCountBase_1414E3A90(g_00000001417F95D0), tTree(tSource)
    {
    }

    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
    static void operator delete(void*) noexcept {}
};

struct Name_1414E3A90
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

struct Object_1414E3A90
{
    String_140035890 tName;         // 0x00
    sub_00000001414E3680* pTree;    // 0x28
    SharedTree_1414E3A90* pShared;  // 0x30
    int nCount;                     // 0x38
    char aUnk3C[0x2C];
    bool bFirst;                    // 0x68
    char aUnk69[0x0F];
    bool bSecond;                   // 0x78
};

// 0x00000001414E3A90
Object_1414E3A90* sub_00000001414E3A90(Object_1414E3A90* pThis, const Name_1414E3A90* pName, const sub_00000001414E3680* pTree, int nCount)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> Object_1414E3A90*
    {
        sub_000000014005CDA0(&pThis->tName, pName->pText, pName->nLength);
        SharedTree_1414E3A90* pShared = new SharedTree_1414E3A90(*pTree);
        pThis->pTree = &pShared->tTree;
        pThis->pShared = pShared;
        pThis->nCount = nCount;
        pThis->bFirst = false;
        pThis->bSecond = false;
        return pThis;
    }();
}
