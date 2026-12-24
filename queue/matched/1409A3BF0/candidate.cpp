// Base destructor: frees the heap buffer when the object owns one, then restores the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Buffer_00000001409A3BF0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps the store in place
    char unk0x08[0x20];
    void* pData;   // 0x28
    char unk0x30[0x08];
    long long nCapacity;   // 0x38: negative when the buffer is not owned
};

// 0x00000001409A3BF0
void sub_00000001409A3BF0(Buffer_00000001409A3BF0* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140B3AC60()->Free(pData);
        pThis->pData = 0;
    }
    pThis->pVtbl = (void**)((char*)g_0000000141645A60);
}
