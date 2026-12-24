extern "C" long _InterlockedDecrement(long volatile* Addend);

struct Shared_141526960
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

extern Shared_141526960* g_0000000141D27810;   // 0x0000000141D27810

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// 0x0000000141526960
void sub_0000000141526960()
{
    Shared_141526960* pShared = g_0000000141D27810;
    if (_InterlockedDecrement(&pShared->nRefCount) <= 0)
    {
        sub_0000000140B3AC60()->Free(pShared);
    }
}
