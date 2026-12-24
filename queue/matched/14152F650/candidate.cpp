// 0x000000014152F650
// Destroys the 0x58-byte entries of the global array g_0000000141D63FF0 and frees its storage unless the array does
// not own it (the top bit of the capacity word).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner
{
    char aData[0x58];
};

void sub_0000000140955570(Owner*self);   // 0x0000000140955570

struct Array_14152F650
{
    Owner* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

extern Array_14152F650 g_0000000141D63FF0;   // 0x0000000141D63FF0

// 0x000000014152F650
void sub_000000014152F650()
{
    Owner* pEnd = g_0000000141D63FF0.pData + g_0000000141D63FF0.nCount;
    for (Owner* p = g_0000000141D63FF0.pData; p != pEnd; ++p)
    {
        sub_0000000140955570(p);
    }
    if (!g_0000000141D63FF0.bNotOwned)
    {
        Owner* pOld = g_0000000141D63FF0.pData;
        sub_0000000140B3AC60()->Free(pOld);
        g_0000000141D63FF0.pData = nullptr;
    }
}
