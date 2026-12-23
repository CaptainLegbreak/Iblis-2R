// A destructor: tears down the members, frees the owned block when it is in use, then falls back to the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_0000000141806320[];   // 0x0000000141806320
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Message_1413C8870
{
    void SharedDtor();   // 0x00000001413C8870
    const void* pVtbl;
    void* pBlock;                           // 0x08
    char unk0x10[0x18 - 0x10];
    long long nBlockSize;                   // 0x18
    char unk0x20[0x68 - 0x20];
    char tMember68[8];                      // 0x68
};

struct Array_140746DE0
{
    ~Array_140746DE0();   // 0x0000000140746DE0
};

// 0x00000001413C8810
void sub_00000001413C8810(Message_1413C8870* pThis)
{
    pThis->pVtbl = g_0000000141806320;
    pThis->SharedDtor();
    ((Array_140746DE0*)(pThis->tMember68))->~Array_140746DE0();
    if (pThis->nBlockSize >= 0)
    {
        void* pBlock = pThis->pBlock;
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    pThis->pVtbl = g_000000014176C5F0;
}
