struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1404CA580
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
    ~Buffer_1404CA580()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_1404CA580
{
    char pad000[0x008];
    Buffer_1404CA580 tFirst;                // 0x008
    char pad020[0x120 - 0x020];
    Buffer_1404CA580 tSecond;               // 0x120
    char pad138[0x540 - 0x138];
};

// Destroys the 0x540-byte elements in [pFirst, pLast).
// 0x00000001404CA580
void sub_00000001404CA580(Element_1404CA580* pFirst, Element_1404CA580* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1404CA580();
    }
}
