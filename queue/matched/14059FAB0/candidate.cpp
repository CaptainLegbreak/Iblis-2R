struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Inner_1405A26B0
{
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0x40];             // 0x18

    Inner_1405A26B0(Inner_1405A26B0&& other) noexcept;   // 0x000000014051EDB0
    ~Inner_1405A26B0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

void sub_0000000140088E90(Inner_1405A26B0* pDst, Inner_1405A26B0* pSrc);   // 0x0000000140088E90

struct Pool_14059FAB0
{
    char aPad[0x38];
    Inner_1405A26B0* pElements;     // 0x38
};

// 0x000000014059FAB0
void sub_000000014059FAB0(Pool_14059FAB0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    Inner_1405A26B0* pA = &pPool->pElements[nIndexA];
    Inner_1405A26B0* pB = &pPool->pElements[nIndexB];
    Inner_1405A26B0 tTmp(static_cast<Inner_1405A26B0&&>(*pA));
    sub_0000000140088E90(pA, pB);
    sub_0000000140088E90(pB, &tTmp);
}
