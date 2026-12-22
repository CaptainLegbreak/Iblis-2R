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

struct Node140A17520
{
    char unk0x00[0x10];
    Node140A17520* pNext;   // 0x10
    char unk0x18[0x18];
    void* p30;              // 0x30
};

struct Unk140A17520
{
    char unk0x00[0x08];
    CRITICAL_SECTION cs;    // 0x08
    Node140A17520* pFirst;  // 0x30 placeholder
};

struct Lock140A17520
{
    CRITICAL_SECTION* m_pLock;
    Lock140A17520(CRITICAL_SECTION* pLock) : m_pLock(pLock) { EnterCriticalSection(m_pLock); }
    ~Lock140A17520() { LeaveCriticalSection(m_pLock); }
};

void sub_0000000140A17470(void* pThis, Node140A17520* pNode); // 0x0000000140A17470

// 0x0000000140A17520
void sub_0000000140A17520(char* pThis)
{
    Lock140A17520 lock((CRITICAL_SECTION*)(pThis + 8));
    Node140A17520* pNode = *(Node140A17520**)(pThis + 0x48);
    while (pNode)
    {
        Node140A17520* pNext = pNode->pNext;
        if (!pNode->p30)
            sub_0000000140A17470(pThis, pNode);
        pNode = pNext;
    }
}
