struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140847410(void* pObject);   // 0x0000000140847410

struct Array_140847010
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Array_140847010()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Member_140847010
{
    char aData[0x18];

    ~Member_140847010() { sub_0000000140847410(this); }
};

struct Element_140847010
{
    char aKey[0x10];            // 0x00
    Array_140847010 tArray;     // 0x10
    Member_140847010 tMember;   // 0x28
};

// Destroys the elements in [pFirst, pLast).
// 0x0000000140847010
void sub_0000000140847010(Element_140847010* pFirst, Element_140847010* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140847010();
}
