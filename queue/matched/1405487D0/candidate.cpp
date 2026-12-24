struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1405487D0
{
    char* pData;
    long long nSize;
    long long nCapacity;   // negative: the buffer is not owned
    ~String_1405487D0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_140533E80
{
    String_1405487D0 tFirst;                // 0x00
    char unk0x18[0x58 - 0x18];
    String_1405487D0 tSecond;               // 0x58
    char unk0x70[0xB0 - 0x70];
    String_1405487D0 tThird;                // 0xB0
    char unk0xC8[0x138 - 0xC8];
};

// Destroys every element in [pBegin, pEnd), freeing the three owned strings of each.
// 0x00000001405487D0
void sub_00000001405487D0(Element_140533E80* pBegin, Element_140533E80* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
        pBegin->~Element_140533E80();
}
