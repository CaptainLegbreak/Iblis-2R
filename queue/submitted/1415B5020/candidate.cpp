extern "C" long _InterlockedDecrement(long volatile* Addend);

struct Shared_1415B5020
{
    long nRefCount;                 // 0x00
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

extern Shared_1415B5020* g_0000000141E16A68;   // 0x0000000141E16A68

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// 0x00000001415B5020
void sub_00000001415B5020()
{
    Shared_1415B5020* pShared = g_0000000141E16A68;
    if (_InterlockedDecrement(&pShared->nRefCount) <= 0)
    {
        sub_0000000140BB4BD0()->Free(pShared);
    }
}
