struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Text_1415AE0E0
{
    char* pData;                    // 0x00
    long long nLength;              // 0x08
    long long nCapacity;            // 0x10, negative when the text is not owned
};

extern Text_1415AE0E0 g_00000001419D4750;   // 0x00000001419D4750

// Static teardown of a global text: frees the buffer when it is owned.
// 0x00000001415AE0E0
void sub_00000001415AE0E0()
{
    if (g_00000001419D4750.nCapacity >= 0)
    {
        char* pData = g_00000001419D4750.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
