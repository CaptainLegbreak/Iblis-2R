// Destructor: own vtable, the buffer member frees its storage unless borrowed (negative capacity), then the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern const char g_000000014171EE30[];   // 0x000000014171EE30
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct sub_000000014137AAD0Obj
{
    const void* pVTable;
    Buffer buffer;
};

// 0x000000014137AAD0
void sub_000000014137AAD0(sub_000000014137AAD0Obj* p)
{
    p->pVTable = g_000000014171EE30;
    p->buffer.~Buffer();
    p->pVTable = g_000000014167F0C8;
}
