extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IAllocator;
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return reinterpret_cast<IAllocator_415AEB00*>(g_pAllocator);
}

struct String_140579E40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reset()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = 0;
        }
    }
    __forceinline void Free()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

unsigned long long sub_000000014005F960(const void* key, unsigned long long len);   // 0x000000014005F960
struct Node_140C2E2D0;
struct String_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

struct Node_140579E40
{
    Node_140579E40* pNext;                  // 0x00
    String_140579E40 tKey;                  // 0x08
};

struct Map_140579E40
{
    unsigned long long nBuckets;            // 0x00
    Node_140579E40** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    struct Iterator
    {
        Node_140579E40** ppBucket;          // 0x00
        Node_140579E40* pNode;              // 0x08
    };
    __forceinline Iterator End() const { return Iterator{ ppBuckets + nBuckets, nullptr }; }
    __forceinline Iterator Find(const String_140579E40& tKey) const
    {
        Node_140579E40** const ppAll = ppBuckets;
        if (!ppAll)
            return Iterator{ (Node_140579E40**)nullptr + nBuckets, nullptr };
        unsigned long long nHash = sub_000000014005F960(tKey.pData, tKey.nSize);
        const unsigned long long nAll = nBuckets;
        nHash &= nAll - 1;
        Node_140579E40** ppBucket = &ppAll[nHash];
        Node_140579E40* pNode = (Node_140579E40*)*sub_0000000140064A60(nHash, (Node_140C2E2D0**)ppBucket, (const String_140C2E2D0*)&tKey);
        if (!pNode)
            ppBucket = ppAll + nAll;
        return Iterator{ ppBucket, pNode };
    }
    __forceinline void Erase(const String_140579E40& tKey)
    {
        const Iterator tFound = Find(tKey);
        Node_140579E40** ppLink = tFound.ppBucket;
        for (Node_140579E40* pNode = *ppLink; pNode;)
        {
            Node_140579E40* pNext = pNode->pNext;
            if (pNode == tFound.pNode)
            {
                pNode->tKey.Free();
                sub_0000000140B3AC60()->Free(pNode);
                *ppLink = pNext;
                --nCount;
                return;
            }
            ppLink = &pNode->pNext;
            pNode = pNext;
        }
    }
};

struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300* pThis, int nId, void* pPayload);   // 0x00000001409A3300
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
struct Owner_14088FD90
{
    void Add(void* pItem);   // 0x000000014088FD90
};

struct Entry_140579E40
{
    String_140579E40 tKey;                  // 0x00
    char unk0x18[0xBC];
    unsigned int nBytes;                    // 0xD4
    void* pView;                            // 0xD8
    void* pBuffer;                          // 0xE0
    void* pTexture;                         // 0xE8
    String_140579E40* pText;                // 0xF0
};

struct Lock_140579E40
{
    void* pLock;

    Lock_140579E40(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_140579E40() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_140579E40
{
    char aData[0x98];                       // 0x00
    void* pLock;                            // 0x98

    __forceinline void Free(void* pMemory)
    {
        Lock_140579E40 tLock(&pLock);
        sub_0000000140B4DDE0(this, (char*)pMemory);
    }
};

struct ListNode_14057C000
{
    ListNode_14057C000* pNext;              // 0x00
    ListNode_14057C000* pPrev;              // 0x08
};
struct EntryNode_140579E40 : ListNode_14057C000
{
    Entry_140579E40* pEntry;                // 0x10
};
struct List_14057C000
{
    ListNode_14057C000 head;                // 0x00
    unsigned long long nCount;              // 0x10

    __forceinline void PopBack()
    {
        ListNode_14057C000* pNode = head.pPrev;
        pNode->pNext->pPrev = pNode->pPrev;
        pNode->pPrev->pNext = pNode->pNext;
        sub_0000000140B3AC60()->Free(pNode);
        --nCount;
    }
};
void sub_000000014057C000(void* pUnused, ListNode_14057C000* pWhere);   // 0x000000014057C000

extern List_14057C000 g_0000000141914C78;   // 0x0000000141914C78
extern unsigned long long g_000000014195A408;   // 0x000000014195A408
extern unsigned long long g_0000000141C814C8;   // 0x0000000141C814C8
extern unsigned long long g_0000000141E07370;   // 0x0000000141E07370
extern char g_0000000141C1C7A8[];   // 0x0000000141C1C7A8
extern Registry_1409A3300 g_0000000141C1D818;   // 0x0000000141C1D818
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D27830;   // 0x0000000141D27830

// Drops the least recently used entries of a cache until it is within its budget, or all of them.
// 0x0000000140579E40
void sub_0000000140579E40(bool bAll)
{
    if (bAll)
        sub_000000014057C000(nullptr, &g_0000000141914C78.head);
    while ((bAll || g_0000000141E07370 > g_0000000141C814C8) && g_0000000141914C78.nCount != 0)
    {
        Entry_140579E40* pEntry = ((EntryNode_140579E40*)g_0000000141914C78.head.pPrev)->pEntry;
        sub_00000001409A3300(&g_0000000141C1D818, 11, pEntry->pTexture);
        sub_00000001409A3300(&g_0000000141C1D818, 25, pEntry->pBuffer);
        reinterpret_cast<Owner_14088FD90*>(g_0000000141C1C7A8)->Add(pEntry->pView);
        g_0000000141E07370 -= pEntry->nBytes;
        if (String_140579E40* pText = pEntry->pText)
        {
            pText->Reset();
            GetAllocator()->Free(pText);
        }
        g_0000000141914C78.PopBack();
        reinterpret_cast<Map_140579E40*>(&g_000000014195A408)->Erase(pEntry->tKey);
        pEntry->tKey.Free();
        reinterpret_cast<Pool_140579E40*>((char*)&g_0000000141D27830)->Free(pEntry);
    }
}
