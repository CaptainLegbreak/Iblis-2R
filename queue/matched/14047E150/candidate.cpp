struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_14047E150
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
    ~Buffer_14047E150()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_14047E150
{
    char pad000[0x008];
    Buffer_14047E150 tFirst;                // 0x008
    char pad020[0x120 - 0x020];
    Buffer_14047E150 tSecond;               // 0x120
    char pad138[0x540 - 0x138];
};

// Destroys the 0x540-byte elements in [pFirst, pLast).
// 0x000000014047E150
void sub_000000014047E150(Element_14047E150* pFirst, Element_14047E150* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_14047E150();
    }
}
