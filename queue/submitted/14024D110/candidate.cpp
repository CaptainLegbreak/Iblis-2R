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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Element_14024D110
{
    int anData[17];
};

struct Array_14024D110
{
    Element_14024D110* pData;       // 0x00
    long long nCount;               // 0x08
    long long nCapacity;            // 0x10

    void MoveTo(Element_14024D110* pTarget);
};

// 0x000000014024D110
void Array_14024D110::MoveTo(Element_14024D110* pTarget)
{
    Element_14024D110* pEnd = pData + nCount;
    for (Element_14024D110* p = pData; p != pEnd; p++)
        *pTarget++ = *p;
    if (nCapacity >= 0)
    {
        Element_14024D110* pOld = pData;
        sub_0000000140BB4BD0()->Free(pOld);
        pData = 0;
    }
}
