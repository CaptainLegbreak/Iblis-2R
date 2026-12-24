struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_1404CE350;
void sub_00000001404CE350(Element_1404CE350* pFirst, Element_1404CE350* pLast);   // 0x00000001404CE350

// The top bit of the capacity word marks storage the array does not own.
struct Array_00000001404C99A0
{
    Element_1404CE350* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_00000001404C99A0()
    {
        sub_00000001404CE350(pData, reinterpret_cast<Element_1404CE350*>(reinterpret_cast<char*>(pData) + nCount * 0x20));
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Entry_00000001404C99A0
{
    void* pKey;                                 // 0x00
    Array_00000001404C99A0 tValues;             // 0x08
};

// Destroys every 0x20-byte entry in [pFirst, pLast): each entry's array of shared references is released and its
// storage freed unless the array does not own it.
// 0x00000001404C99A0
void sub_00000001404C99A0(Entry_00000001404C99A0* pFirst, Entry_00000001404C99A0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_00000001404C99A0();
}
