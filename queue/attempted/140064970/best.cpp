// 0x0000000140064970: tears down a pooled node list.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_1405DB530;

void sub_0000000140B437E0(Registry_1405DB530* pRegistry, void* pEntry);   // 0x0000000140B437E0

extern void* g_0000000141C1BED0;   // 0x0000000141C1BED0
extern _RTL_SRWLOCK g_0000000141C1BED8;   // 0x0000000141C1BED8

struct Node_140064970
{
    char aUnk00[0x08];
    void* pUnk08;                                    // +0x08
    Node_140064970* pNext;                           // +0x10
};

struct List_140064970
{
    Node_140064970* pHead;                           // +0x00
    char aUnk08[0x08];
    Node_140064970* pTail;                           // +0x10
    char aUnk18[0x08];
    void* pBuffer;                                   // +0x20
};

struct Object_140064970
{
    char aUnk00[0x18];
    List_140064970* pList;                           // +0x18
};

// Returns every pooled node before the tail to the registry at 0x141C1BED0 under its lock, then frees the list.
// 0x0000000140064970
void sub_0000000140064970(Object_140064970* pObject)
{
    List_140064970* pList = pObject->pList;
    if (!pList)
        return;
    Node_140064970* pNode = pList->pHead;
    if (pNode)
    {
        while (pNode != pList->pTail)
        {
            Node_140064970* pNext = pNode->pNext;
            AcquireSRWLockExclusive(&g_0000000141C1BED8);
            sub_0000000140B437E0((Registry_1405DB530*)g_0000000141C1BED0, pNode);
            ReleaseSRWLockExclusive(&g_0000000141C1BED8);
            pList->pHead = pNext;
            pNode = pNext;
            if (!pNode)
                break;
        }
        if (pNode && pNode == pList->pTail)
            pNode->pUnk08 = nullptr;
    }
    void* pBuffer = pList->pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    GetAllocator()->Free(pList);
}
