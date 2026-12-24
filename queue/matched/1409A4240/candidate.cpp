struct RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);
void sub_00000001409A4910(char* pThis);   // 0x00000001409A4910
// iblis: differs this caller passes only the object
extern void* g_0000000141675EB8[];   // 0x0000000141675EB8
struct IAllocator1409A4240 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct Node140A16E50
{
    Node140A16E50* pNext;
};
struct D2Object1409A4240Strc
{
    const void* pVTable;
    RTL_CRITICAL_SECTION Lock;
    IAllocator1409A4240* pAllocator;
    void* pUnused38;
    Node140A16E50* pHead;
};

// Destructor: shuts down, frees every node of the free list, then deletes the lock.
// 0x00000001409A4240
void sub_00000001409A4240(D2Object1409A4240Strc* pObject)
{
    pObject->pVTable = (const void*)g_0000000141675EB8;
    sub_00000001409A4910((char*)pObject);
    while (pObject->pHead)
    {
        Node140A16E50* pNode = pObject->pHead;
        Node140A16E50* pNext = pNode->pNext;
        pObject->pAllocator->Free(pNode);
        pObject->pHead = pNext;
    }
    DeleteCriticalSection(&pObject->Lock);
}
