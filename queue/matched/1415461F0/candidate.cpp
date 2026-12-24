extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Value_1415461F0
{
    void* pData;        // 0x00
    void* pExtra;       // 0x08
    int nType;          // 0x10, 3 when pData is an owned block
};
extern Value_1415461F0 g_0000000141D6B9C8;   // 0x0000000141D6B9C8

// Exit-time reset of a global value: frees an owned block, then clears it.
// 0x00000001415461F0
void sub_00000001415461F0()
{
    if (g_0000000141D6B9C8.nType == 3 && g_0000000141D6B9C8.pData)
        sub_0000000140B3AC60()->Free(g_0000000141D6B9C8.pData);
    memset(&g_0000000141D6B9C8, 0, sizeof(g_0000000141D6B9C8));
}
