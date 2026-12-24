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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1405DF620
{
    Node_1405DF620* pNext;              // 0x00
};

struct List_1405DF770;
void sub_00000001405DF770(List_1405DF770* pThis);   // 0x00000001405DF770

extern _RTL_SRWLOCK g_0000000141997338;   // 0x0000000141997338
extern unsigned long long g_0000000141997340;   // 0x0000000141997340
extern Node_1405DF620** g_0000000141997348;   // 0x0000000141997348
extern unsigned long long g_0000000141997350;   // 0x0000000141997350
extern List_1405DF770 g_0000000141997360;   // 0x0000000141997360

// Empties the global table under its lock: frees every node in every bucket, then clears the list.
// 0x00000001405DF620
void sub_00000001405DF620()
{
    AcquireSRWLockExclusive(&g_0000000141997338);
    if (g_0000000141997348)
    {
        for (unsigned long long i = 0; i < g_0000000141997340; ++i)
        {
            Node_1405DF620* pNode = g_0000000141997348[i];
            while (pNode)
            {
                Node_1405DF620* pNext = pNode->pNext;
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            g_0000000141997348[i] = nullptr;
        }
    }
    g_0000000141997350 = 0;
    sub_00000001405DF770(&g_0000000141997360);
    ReleaseSRWLockExclusive(&g_0000000141997338);
}
