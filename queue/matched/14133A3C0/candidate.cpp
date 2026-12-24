// A destructor: tears down the members, frees the owned block when it is in use, then falls back to the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_00000001417197E0[];   // 0x00000001417197E0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Message_14133A420
{
    void SharedDtor();   // 0x000000014133A420
    const void* pVtbl;
    void* pBlock;                           // 0x08
    char unk0x10[0x18 - 0x10];
    long long nBlockSize;                   // 0x18
    char unk0x20[0x68 - 0x20];
    char tMember68[8];                      // 0x68
};

struct Array_1406D70E0
{
    ~Array_1406D70E0();   // 0x00000001406D70E0
};

// 0x000000014133A3C0
void sub_000000014133A3C0(Message_14133A420* pThis)
{
    pThis->pVtbl = g_00000001417197E0;
    pThis->SharedDtor();
    ((Array_1406D70E0*)(pThis->tMember68))->~Array_1406D70E0();
    if (pThis->nBlockSize >= 0)
    {
        void* pBlock = pThis->pBlock;
        sub_0000000140B3AC60()->Free(pBlock);
    }
    pThis->pVtbl = g_000000014167F0C8;
}
