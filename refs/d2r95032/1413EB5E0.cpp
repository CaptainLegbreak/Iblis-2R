// Destructor: own vtable, the buffer member frees its storage unless borrowed (negative capacity), then the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_0000000141808828[];   // 0x0000000141808828
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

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
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct sub_00000001413EB5E0Obj
{
    const void* pVTable;
    Buffer buffer;
};

// 0x00000001413EB5E0
void sub_00000001413EB5E0(sub_00000001413EB5E0Obj* p)
{
    p->pVTable = g_0000000141808828;
    p->buffer.~Buffer();
    p->pVTable = g_000000014176C5F0;
}
