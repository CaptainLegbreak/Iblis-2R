struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_14064EF40
{
    Node_14064EF40* pNext;              // 0x00
};

struct List_14064F090;
void sub_000000014064F090(List_14064F090* pThis);   // 0x000000014064F090

extern _RTL_SRWLOCK g_0000000141A86538;   // 0x0000000141A86538
extern char g_0000000141A86540[];   // 0x0000000141A86540
// iblis: differs the bucket count; other units only take its address
extern Node_14064EF40** g_0000000141A86548;   // 0x0000000141A86548
// iblis: differs the bucket array, declared void* elsewhere
extern unsigned long long g_0000000141A86550;   // 0x0000000141A86550
extern char g_0000000141A86560[];   // 0x0000000141A86560
// iblis: differs the list object; other units only take its address

// Empties the global table under its lock: frees every node in every bucket, then clears the list.
// 0x000000014064EF40
void sub_000000014064EF40()
{
    AcquireSRWLockExclusive(&g_0000000141A86538);
    if (g_0000000141A86548)
    {
        for (unsigned long long i = 0; i < (*(unsigned long long*)g_0000000141A86540); ++i)
        {
            Node_14064EF40* pNode = g_0000000141A86548[i];
            while (pNode)
            {
                Node_14064EF40* pNext = pNode->pNext;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            g_0000000141A86548[i] = nullptr;
        }
    }
    g_0000000141A86550 = 0;
    sub_000000014064F090((List_14064F090*)g_0000000141A86560);
    ReleaseSRWLockExclusive(&g_0000000141A86538);
}
