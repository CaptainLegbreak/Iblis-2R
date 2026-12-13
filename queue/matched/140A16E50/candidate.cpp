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
void sub_0000000140A17520(char* pThis);   // 0x0000000140A17520
// iblis: differs this caller passes only the object
extern void* g_00000001417630E0[];   // 0x00000001417630E0
struct IAllocator140A16E50 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct Node140A16E50
{
    Node140A16E50* pNext;
};
struct D2Object140A16E50Strc
{
    const void* pVTable;
    RTL_CRITICAL_SECTION Lock;
    IAllocator140A16E50* pAllocator;
    void* pUnused38;
    Node140A16E50* pHead;
};

// Destructor: shuts down, frees every node of the free list, then deletes the lock.
// 0x0000000140A16E50
void sub_0000000140A16E50(D2Object140A16E50Strc* pObject)
{
    pObject->pVTable = (const void*)g_00000001417630E0;
    sub_0000000140A17520((char*)pObject);
    while (pObject->pHead)
    {
        Node140A16E50* pNode = pObject->pHead;
        Node140A16E50* pNext = pNode->pNext;
        pObject->pAllocator->Free(pNode);
        pObject->pHead = pNext;
    }
    DeleteCriticalSection(&pObject->Lock);
}
