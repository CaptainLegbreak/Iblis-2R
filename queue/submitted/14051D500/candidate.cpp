struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_14051D500
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10, negative: storage not owned

    ~Buffer_14051D500()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_14051D500
{
    Buffer_14051D500 buffer;                    // 0x00
    char unk0x18[0x20];
};

struct Array_14051D500
{
    Element_14051D500* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08

    Element_14051D500* begin() { return pData; }
    Element_14051D500* end() { return pData + nCount; }
};

// Destroys every element (freeing each owned buffer) and empties the array.
// 0x000000014051D500
void sub_000000014051D500(Array_14051D500* pArray)
{
    for (Element_14051D500& element : *pArray)
        element.~Element_14051D500();
    pArray->nCount = 0;
}
