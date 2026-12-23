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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator;
struct DefaultAllocator
{
    const void* pVtbl;                      // 0x00
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return reinterpret_cast<IAllocator_415AEB00*>(g_pAllocator);
}

struct String_1405E89F0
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
            sub_0000000140BB4BD0()->Free(pOld);
            pData = 0;
        }
    }
    __forceinline void Free()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

unsigned long long sub_0000000140064860(const void* key, unsigned long long len);   // 0x0000000140064860
struct Node_140CA9E50;
struct String_140CA9E50;
Node_140CA9E50** sub_0000000140069FB0(unsigned long long nIndex, Node_140CA9E50** ppBucket, const String_140CA9E50* pKey);   // 0x0000000140069FB0

struct Node_1405E89F0
{
    Node_1405E89F0* pNext;                  // 0x00
    String_1405E89F0 tKey;                  // 0x08
};

struct Map_1405E89F0
{
    unsigned long long nBuckets;            // 0x00
    Node_1405E89F0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    __forceinline void Erase(const String_1405E89F0& tKey)
    {
        if (Node_1405E89F0** ppData = ppBuckets)
        {
            unsigned long long nHash = sub_0000000140064860(tKey.pData, tKey.nSize);
            nHash &= nBuckets - 1;
            Node_1405E89F0** ppLink = &ppData[nHash];
            Node_1405E89F0* pFound = (Node_1405E89F0*)*sub_0000000140069FB0(nHash, (Node_140CA9E50**)ppLink, (const String_140CA9E50*)&tKey);
            if (!pFound)
                return;
            for (Node_1405E89F0* pNode = *ppLink; pNode;)
            {
                Node_1405E89F0* pNext = pNode->pNext;
                if (pNode == pFound)
                {
                    pNode->tKey.Free();
                    sub_0000000140BB4BD0()->Free(pNode);
                    *ppLink = pNext;
                    --nCount;
                    return;
                }
                ppLink = &pNode->pNext;
                pNode = pNext;
            }
        }
    }
};

struct Registry_140A15F10;
void sub_0000000140A15F10(Registry_140A15F10* pThis, int nId, void* pPayload);   // 0x0000000140A15F10
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
struct Owner_140901330
{
    void Add(void* pItem);   // 0x0000000140901330
};

struct Entry_1405E89F0
{
    String_1405E89F0 tKey;                  // 0x00
    char unk0x18[0xBC];
    unsigned int nBytes;                    // 0xD4
    void* pView;                            // 0xD8
    void* pBuffer;                          // 0xE0
    void* pTexture;                         // 0xE8
    String_1405E89F0* pText;                // 0xF0
};

struct Lock_1405E89F0
{
    void* pLock;

    Lock_1405E89F0(void* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~Lock_1405E89F0() { ReleaseSRWLockExclusive(pLock); }
};

struct Pool_1405E89F0
{
    char aData[0x98];                       // 0x00
    void* pLock;                            // 0x98

    __forceinline void Free(void* pMemory)
    {
        Lock_1405E89F0 tLock(&pLock);
        sub_0000000140BC8180(this, (char*)pMemory);
    }
};

struct ListNode_1405EABA0
{
    ListNode_1405EABA0* pNext;              // 0x00
    ListNode_1405EABA0* pPrev;              // 0x08
};
struct EntryNode_1405E89F0 : ListNode_1405EABA0
{
    Entry_1405E89F0* pEntry;                // 0x10
};
struct List_1405EABA0
{
    ListNode_1405EABA0 head;                // 0x00
    unsigned long long nCount;              // 0x10

    __forceinline void PopBack()
    {
        ListNode_1405EABA0* pNode = head.pPrev;
        pNode->pNext->pPrev = pNode->pPrev;
        pNode->pPrev->pNext = pNode->pNext;
        sub_0000000140BB4BD0()->Free(pNode);
        --nCount;
    }
};
void sub_00000001405EABA0(void* pUnused, ListNode_1405EABA0* pWhere);   // 0x00000001405EABA0

extern List_1405EABA0 g_00000001419F93C8;   // 0x00000001419F93C8
extern unsigned long long g_0000000141A49608;   // 0x0000000141A49608
extern unsigned long long g_0000000141D706D8;   // 0x0000000141D706D8
extern unsigned long long g_0000000141EEE5D8;   // 0x0000000141EEE5D8
extern char g_0000000141D0B978[];   // 0x0000000141D0B978
extern Registry_140A15F10 g_0000000141D0C9E8;   // 0x0000000141D0C9E8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E16AB0;   // 0x0000000141E16AB0

// Drops the least recently used entries of a cache until it is within its budget, or all of them.
// 0x00000001405E89F0
void sub_00000001405E89F0(bool bAll)
{
    if (bAll)
        sub_00000001405EABA0(nullptr, &g_00000001419F93C8.head);
    while ((bAll || g_0000000141EEE5D8 > g_0000000141D706D8) && g_00000001419F93C8.nCount != 0)
    {
        Entry_1405E89F0* pEntry = ((EntryNode_1405E89F0*)g_00000001419F93C8.head.pPrev)->pEntry;
        sub_0000000140A15F10(&g_0000000141D0C9E8, 11, pEntry->pTexture);
        sub_0000000140A15F10(&g_0000000141D0C9E8, 25, pEntry->pBuffer);
        reinterpret_cast<Owner_140901330*>(g_0000000141D0B978)->Add(pEntry->pView);
        g_0000000141EEE5D8 -= pEntry->nBytes;
        if (String_1405E89F0* pText = pEntry->pText)
        {
            pText->Reset();
            GetAllocator()->Free(pText);
        }
        g_00000001419F93C8.PopBack();
        reinterpret_cast<Map_1405E89F0*>(&g_0000000141A49608)->Erase(pEntry->tKey);
        pEntry->tKey.Free();
        reinterpret_cast<Pool_1405E89F0*>((char*)&g_0000000141E16AB0)->Free(pEntry);
    }
}
