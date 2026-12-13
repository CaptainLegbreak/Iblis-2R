// At exit: frees the global value's heap data when it holds kind 3, then resets the whole value.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1415DB180
{
    void* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
};
struct Value_1415DB180
{
    Buffer_1415DB180 tBuffer;    // 0x00
    long long nKind;             // 0x10 (compared as an int)
};
extern Value_1415DB180 g_0000000141EBD5F0;   // 0x0000000141EBD5F0

// 0x00000001415DB180
void sub_00000001415DB180()
{
    if ((int)g_0000000141EBD5F0.nKind == 3 && g_0000000141EBD5F0.tBuffer.pData)
        sub_0000000140BB4BD0()->Free(g_0000000141EBD5F0.tBuffer.pData);
    g_0000000141EBD5F0.tBuffer = Buffer_1415DB180();
    g_0000000141EBD5F0.nKind = 0;
}
