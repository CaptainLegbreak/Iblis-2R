struct Array_14005CC40;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct DynArray
{
    void* pData;                            // 0x00
    __int64 nCount;                         // 0x08
    __int64 nCapacity;                      // 0x10
};
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

struct Buffer_140BF2890
{
    void* pData;                            // 0x00
    __int64 nCount;                         // 0x08
    __int64 nCapacity;                      // 0x10 (negative: storage not owned)
    ~Buffer_140BF2890()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_140BF2890
{
    Buffer_140BF2890 tFirst;                // 0x00
    char pad18[0x28 - 0x18];
    Buffer_140BF2890 tSecond;               // 0x28
    char pad40[0x50 - 0x40];
    DynArray tThird;                        // 0x50
    char pad68[0x70 - 0x68];
    ~Element_140BF2890() { sub_000000014005CC40(reinterpret_cast<Array_14005CC40*>(&tThird)); }
};

// Destroys the 0x70-byte elements in [pFirst, pLast).
// 0x0000000140BF2890
void sub_0000000140BF2890(Element_140BF2890* pFirst, Element_140BF2890* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140BF2890();
    }
}
