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

struct Block_1409A4860
{
    char unk0x00[0x10];
    Block_1409A4860* pNext;   // 0x10
    char unk0x18[0x18];
    void* p30;              // 0x30
};

struct Unk1409A4910
{
    char unk0x00[0x08];
    CRITICAL_SECTION cs;    // 0x08
    Block_1409A4860* pFirst;  // 0x30 placeholder
};

struct Lock1409A4910
{
    CRITICAL_SECTION* m_pLock;
    Lock1409A4910(CRITICAL_SECTION* pLock) : m_pLock(pLock) { EnterCriticalSection(m_pLock); }
    ~Lock1409A4910() { LeaveCriticalSection(m_pLock); }
};

struct Pool_1409A4860
{
    void FreeBlock(Block_1409A4860* pBlock);   // 0x00000001409A4860
};

// 0x00000001409A4910
void sub_00000001409A4910(char* pThis)
{
    Lock1409A4910 lock((CRITICAL_SECTION*)(pThis + 8));
    Block_1409A4860* pNode = *(Block_1409A4860**)(pThis + 0x48);
    while (pNode)
    {
        Block_1409A4860* pNext = pNode->pNext;
        if (!pNode->p30)
            ((Pool_1409A4860*)pThis)->FreeBlock(pNode);
        pNode = pNext;
    }
}
