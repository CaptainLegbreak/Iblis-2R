struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Text_1415ADF90
{
    char* pData;                    // 0x00
    long long nLength;              // 0x08
    long long nCapacity;            // 0x10, negative when the text is not owned
};

extern Text_1415ADF90 g_00000001419D46A8;   // 0x00000001419D46A8

// Static teardown of a global text: frees the buffer when it is owned.
// 0x00000001415ADF90
void sub_00000001415ADF90()
{
    if (g_00000001419D46A8.nCapacity >= 0)
    {
        char* pData = g_00000001419D46A8.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
