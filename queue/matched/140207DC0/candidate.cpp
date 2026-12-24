// Moves the array's 0x44-byte elements out to pTarget, then frees its storage through the default allocator when the
// capacity is not negative and clears the data pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_140207DC0
{
    int anData[17];
};

struct Array_140207DC0
{
    Element_140207DC0* pData;       // 0x00
    long long nCount;               // 0x08
    long long nCapacity;            // 0x10

    void MoveTo(Element_140207DC0* pTarget);
};

// 0x0000000140207DC0
void Array_140207DC0::MoveTo(Element_140207DC0* pTarget)
{
    Element_140207DC0* pEnd = pData + nCount;
    for (Element_140207DC0* p = pData; p != pEnd; p++)
        *pTarget++ = *p;
    if (nCapacity >= 0)
    {
        Element_140207DC0* pOld = pData;
        sub_0000000140B3AC60()->Free(pOld);
        pData = 0;
    }
}
