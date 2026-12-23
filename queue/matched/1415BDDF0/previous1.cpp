// 0x00000001415BDDF0
// Destroys the 0x58-byte entries of the global array g_0000000141E532A0 and frees its storage unless the array does
// not own it (the top bit of the capacity word).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1415BDDF0
{
    char aData[0x58];
};

void sub_00000001409C8180(Entry_1415BDDF0* pEntry);   // 0x00000001409C8180

struct Array_1415BDDF0
{
    Entry_1415BDDF0* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

extern Array_1415BDDF0 g_0000000141E532A0;   // 0x0000000141E532A0

// 0x00000001415BDDF0
void sub_00000001415BDDF0()
{
    Entry_1415BDDF0* pEnd = g_0000000141E532A0.pData + g_0000000141E532A0.nCount;
    for (Entry_1415BDDF0* p = g_0000000141E532A0.pData; p != pEnd; ++p)
    {
        sub_00000001409C8180(p);
    }
    if (!g_0000000141E532A0.bNotOwned)
    {
        Entry_1415BDDF0* pOld = g_0000000141E532A0.pData;
        sub_0000000140BB4BD0()->Free(pOld);
        g_0000000141E532A0.pData = nullptr;
    }
}
