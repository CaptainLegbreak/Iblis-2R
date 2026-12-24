struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1404AF1D0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10, negative: storage not owned

    ~Buffer_1404AF1D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_1404AF1D0
{
    Buffer_1404AF1D0 buffer;                    // 0x00
    char unk0x18[0x20];
};

struct Array_1404AF1D0
{
    Element_1404AF1D0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08

    Element_1404AF1D0* begin() { return pData; }
    Element_1404AF1D0* end() { return pData + nCount; }
};

// Destroys every element (freeing each owned buffer) and empties the array.
// 0x00000001404AF1D0
void sub_00000001404AF1D0(Array_1404AF1D0* pArray)
{
    for (Element_1404AF1D0& element : *pArray)
        element.~Element_1404AF1D0();
    pArray->nCount = 0;
}
