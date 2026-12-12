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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_1415DAF00
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    int nType;                              // 0x10
    int nFlags;                             // 0x14
};

extern Value_1415DAF00 g_0000000141EBD5D0;   // 0x0000000141EBD5D0

// 0x00000001415DAF00
void sub_00000001415DAF00()
{
    if (g_0000000141EBD5D0.nType == 3 && g_0000000141EBD5D0.pData)
        sub_0000000140BB4BD0()->Free(g_0000000141EBD5D0.pData);
    memset(&g_0000000141EBD5D0, 0, sizeof(g_0000000141EBD5D0));
}
