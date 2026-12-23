// Base destructor: frees the heap buffer when the object owns one, then restores the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Buffer_0000000140A21160
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps the store in place
    char unk0x08[0x50];
    void* pData;   // 0x58
    char unk0x60[0x08];
    long long nCapacity;   // 0x68: negative when the buffer is not owned
};

// 0x0000000140A21160
void sub_0000000140A21160(Buffer_0000000140A21160* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pThis->pData = 0;
    }
    pThis->pVtbl = (void**)((char*)g_00000001417320E0);
}
