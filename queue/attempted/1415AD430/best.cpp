struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String
{
    char* pData;                              // 0x00
    unsigned long long nSize;                 // 0x08
    long long nCapacity;                      // 0x10
};
extern String g_00000001419D4278;   // 0x00000001419D4278

// 0x00000001415AD430
void sub_00000001415AD430()
{
    if (g_00000001419D4278.nCapacity < 0)
        return;
    char* p = g_00000001419D4278.pData;
    sub_0000000140BB4BD0()->Free(p);
}
