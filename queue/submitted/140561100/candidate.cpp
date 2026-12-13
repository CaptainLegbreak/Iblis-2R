struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140561100
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_140561100()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140561100
{
    Buffer_140561100 tFirst;                // 0x00
    char aUnk18[0x58 - 0x18];
    Buffer_140561100 tSecond;               // 0x58
    char aUnk70[0xB2 - 0x70];
    bool bReady;                            // 0xB2
};

// 0x0000000140561100
void sub_0000000140561100(Object_140561100* pThis)
{
    pThis->bReady = false;
    pThis->tSecond.~Buffer_140561100();
    pThis->tFirst.~Buffer_140561100();
}
