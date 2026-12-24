extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Value_14154C6E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    int nType;                              // 0x10
    int nFlags;                             // 0x14
};

extern Value_14154C6E0 g_0000000141DCE200;   // 0x0000000141DCE200

// 0x000000014154C6E0
void sub_000000014154C6E0()
{
    if (g_0000000141DCE200.nType == 3 && g_0000000141DCE200.pData)
        sub_0000000140B3AC60()->Free(g_0000000141DCE200.pData);
    memset(&g_0000000141DCE200, 0, sizeof(g_0000000141DCE200));
}
