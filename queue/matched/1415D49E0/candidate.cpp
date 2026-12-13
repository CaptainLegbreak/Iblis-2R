extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_1415D49E0
{
    void* pData;        // 0x00
    void* pExtra;       // 0x08
    int nType;          // 0x10, 3 when pData is an owned block
};
extern Value_1415D49E0 g_0000000141EAAFE0;   // 0x0000000141EAAFE0

// Exit-time reset of a global value: frees an owned block, then clears it.
// 0x00000001415D49E0
void sub_00000001415D49E0()
{
    if (g_0000000141EAAFE0.nType == 3 && g_0000000141EAAFE0.pData)
        sub_0000000140BB4BD0()->Free(g_0000000141EAAFE0.pData);
    memset(&g_0000000141EAAFE0, 0, sizeof(g_0000000141EAAFE0));
}
