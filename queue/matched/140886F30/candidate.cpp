// 0x0000000140886F30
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001404D9940(void* pFirst, void* pLast);   // 0x00000001404D9940
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Element_140886F30
{
    void* p00;
    void* p08;
};

struct Array_140886F30
{
    Element_140886F30* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140886F30()
    {
        sub_00000001404D9940(pData, pData + nCount);
        if (!bNotOwned)
        {
            Element_140886F30* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Entry_140886F30
{
    void* p00;                                  // 0x00
    Array_140886F30 tArray;                     // 0x08
    char aData[0x40];                           // 0x20
};

// 0x0000000140886F30
void sub_0000000140886F30(Entry_140886F30* pFirst, Entry_140886F30* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Entry_140886F30();
    }
}
