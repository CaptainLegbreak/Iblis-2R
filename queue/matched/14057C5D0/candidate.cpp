struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_14057C5D0
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
};

extern _RTL_SRWLOCK g_0000000141D278C8;   // 0x0000000141D278C8
struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D27830;   // 0x0000000141D27830
void sub_0000000140B4DDE0(void* pList, char* pEntry);   // 0x0000000140B4DDE0

// Frees the entry's buffer, then removes the entry from the shared list under its lock.
// 0x000000014057C5D0
void sub_000000014057C5D0(void* pUnused, Array_14057C5D0* pEntry)
{
    if (pEntry->nCapacity >= 0)
    {
        void* pData = pEntry->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    AcquireSRWLockExclusive(&g_0000000141D278C8);
    sub_0000000140B4DDE0((char*)&g_0000000141D27830, reinterpret_cast<char*>(pEntry));
    ReleaseSRWLockExclusive(&g_0000000141D278C8);
}
