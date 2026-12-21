// 0x00000001408F8320
// Destroys a range of 0x60-byte entries: each entry's array at +0x08 destroys its 0x10-byte elements and frees its
// storage unless it does not own it (the top bit of the capacity word).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140548190(void* pFirst, void* pLast);   // 0x0000000140548190
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Element_1408F8320
{
    void* p00;
    void* p08;
};

struct Array_1408F8320
{
    Element_1408F8320* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1408F8320()
    {
        sub_0000000140548190(pData, pData + nCount);
        if (!bNotOwned)
        {
            Element_1408F8320* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Entry_1408F8320
{
    void* p00;                                  // 0x00
    Array_1408F8320 tArray;                     // 0x08
    char aData[0x40];                           // 0x20
};

// 0x00000001408F8320
void sub_00000001408F8320(Entry_1408F8320* pFirst, Entry_1408F8320* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Entry_1408F8320();
    }
}
