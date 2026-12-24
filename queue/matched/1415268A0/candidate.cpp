extern "C" long _InterlockedDecrement(long volatile* Addend);

struct Shared_1415268A0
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

extern Shared_1415268A0* g_0000000141D277E8;   // 0x0000000141D277E8

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// 0x00000001415268A0
void sub_00000001415268A0()
{
    Shared_1415268A0* pShared = g_0000000141D277E8;
    if (_InterlockedDecrement(&pShared->nRefCount) <= 0)
    {
        sub_0000000140B3AC60()->Free(pShared);
    }
}
