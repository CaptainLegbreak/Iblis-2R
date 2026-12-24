struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1404F2680
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_1404F2680()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1404F2680
{
    Buffer_1404F2680 tFirst;                // 0x00
    char aUnk18[0x58 - 0x18];
    Buffer_1404F2680 tSecond;               // 0x58
    char aUnk70[0xB2 - 0x70];
    bool bReady;                            // 0xB2
};

// 0x00000001404F2680
void sub_00000001404F2680(Object_1404F2680* pThis)
{
    pThis->bReady = false;
    pThis->tSecond.~Buffer_1404F2680();
    pThis->tFirst.~Buffer_1404F2680();
}
