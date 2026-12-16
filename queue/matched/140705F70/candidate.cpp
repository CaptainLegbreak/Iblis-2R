struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_140705F70
{
    Buffer tFirst;                          // 0x00
    unsigned char pad18[0xB8 - 0x18];
    Buffer tSecond;                         // 0xB8
    unsigned char padD0[0x128 - 0xD0];
};

// Destroys the elements in [pFirst, pLast): each frees its two owned buffers.
// 0x0000000140705F70
void sub_0000000140705F70(Element_140705F70* pFirst, Element_140705F70* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Element_140705F70();
}
