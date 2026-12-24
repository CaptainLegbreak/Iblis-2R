struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_00000001407D62D0(void* pObject);   // 0x00000001407D62D0

struct Array_1407D5ED0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Array_1407D5ED0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Member_1407D5ED0
{
    char aData[0x18];

    ~Member_1407D5ED0() { sub_00000001407D62D0(this); }
};

struct Element_1407D5ED0
{
    char aKey[0x10];            // 0x00
    Array_1407D5ED0 tArray;     // 0x10
    Member_1407D5ED0 tMember;   // 0x28
};

// Destroys the elements in [pFirst, pLast).
// 0x00000001407D5ED0
void sub_00000001407D5ED0(Element_1407D5ED0* pFirst, Element_1407D5ED0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_1407D5ED0();
}
