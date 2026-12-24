struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_0000000141548880
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

void sub_00000001400C3E50(void* pObject);   // 0x00000001400C3E50
// iblis: differs takes the object in rcx here; the other unit declares it with no parameters
extern char g_0000000142530F88[];   // 0x0000000142530F88
extern Buffer_0000000141548880 g_000000014252E670;   // 0x000000014252E670

// At-exit destructor of a global: one member's destructor, then its buffer.
// 0x0000000141548880
void sub_0000000141548880()
{
    sub_00000001400C3E50(g_0000000142530F88);
    if (g_000000014252E670.nCapacity >= 0)
    {
        void* pMemory = g_000000014252E670.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_000000014252E670.pData = nullptr;
    }
}
