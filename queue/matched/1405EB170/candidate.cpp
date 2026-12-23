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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1405EB170
{
    void* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
};

extern _RTL_SRWLOCK g_0000000141E16B48;   // 0x0000000141E16B48
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E16AB0;   // 0x0000000141E16AB0
void sub_0000000140BC8180(void* pList, char* pEntry);   // 0x0000000140BC8180

// Frees the entry's buffer, then removes the entry from the shared list under its lock.
// 0x00000001405EB170
void sub_00000001405EB170(void* pUnused, Array_1405EB170* pEntry)
{
    if (pEntry->nCapacity >= 0)
    {
        void* pData = pEntry->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    AcquireSRWLockExclusive(&g_0000000141E16B48);
    sub_0000000140BC8180((char*)&g_0000000141E16AB0, reinterpret_cast<char*>(pEntry));
    ReleaseSRWLockExclusive(&g_0000000141E16B48);
}
