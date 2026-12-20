// 0x0000000140069EC0: tears down a pooled node list.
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct _RTL_SRWLOCK
{
    void* Ptr;
};

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_14064ACE0;

void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0

extern void* g_0000000141D0B0F0;   // 0x0000000141D0B0F0
extern _RTL_SRWLOCK g_0000000141D0B0F8;   // 0x0000000141D0B0F8

struct Node_140069EC0
{
    char aUnk00[0x08];
    void* pUnk08;                                    // +0x08
    Node_140069EC0* pNext;                           // +0x10
};

struct List_140069EC0
{
    Node_140069EC0* pHead;                           // +0x00
    char aUnk08[0x08];
    Node_140069EC0* pTail;                           // +0x10
    char aUnk18[0x08];
    void* pBuffer;                                   // +0x20
};

struct Object_140069EC0
{
    char aUnk00[0x18];
    List_140069EC0* pList;                           // +0x18
};

// Returns every pooled node before the tail to the registry at 0x141D0B0F0 under its lock, then frees the list.
// 0x0000000140069EC0
void sub_0000000140069EC0(Object_140069EC0* pObject)
{
    List_140069EC0* pList = pObject->pList;
    if (!pList)
        return;
    Node_140069EC0* pNode = pList->pHead;
    if (pNode)
    {
        while (pNode != pList->pTail)
        {
            Node_140069EC0* pNext = pNode->pNext;
            AcquireSRWLockExclusive(&g_0000000141D0B0F8);
            sub_0000000140BBDAF0((Registry_14064ACE0*)g_0000000141D0B0F0, pNode);
            ReleaseSRWLockExclusive(&g_0000000141D0B0F8);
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
