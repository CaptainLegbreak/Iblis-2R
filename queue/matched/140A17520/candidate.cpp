// Under the object's lock, walks the list at +0x48 and handles every node whose +0x30 is empty.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Block_140A17470
{
    char unk0x00[0x10];
    Block_140A17470* pNext;   // 0x10
    char unk0x18[0x18];
    void* p30;              // 0x30
};

struct Unk140A17520
{
    char unk0x00[0x08];
    CRITICAL_SECTION cs;    // 0x08
    Block_140A17470* pFirst;  // 0x30 placeholder
};

struct Lock140A17520
{
    CRITICAL_SECTION* m_pLock;
    Lock140A17520(CRITICAL_SECTION* pLock) : m_pLock(pLock) { EnterCriticalSection(m_pLock); }
    ~Lock140A17520() { LeaveCriticalSection(m_pLock); }
};

struct Pool_140A17470
{
    void FreeBlock(Block_140A17470* pBlock);   // 0x0000000140A17470
};

// 0x0000000140A17520
void sub_0000000140A17520(char* pThis)
{
    Lock140A17520 lock((CRITICAL_SECTION*)(pThis + 8));
    Block_140A17470* pNode = *(Block_140A17470**)(pThis + 0x48);
    while (pNode)
    {
        Block_140A17470* pNext = pNode->pNext;
        if (!pNode->p30)
            ((Pool_140A17470*)pThis)->FreeBlock(pNode);
        pNode = pNext;
    }
}
