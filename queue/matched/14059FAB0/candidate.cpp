struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0x40];             // 0x18

    String_140088E90(String_140088E90&& other) noexcept;   // 0x000000014051EDB0
    ~String_140088E90()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};


struct Pool_14059FAB0
{
    char aPad[0x38];
    String_140088E90* pElements;     // 0x38
};

// 0x000000014059FAB0
void sub_000000014059FAB0(Pool_14059FAB0* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    String_140088E90* pA = &pPool->pElements[nIndexA];
    String_140088E90* pB = &pPool->pElements[nIndexB];
    String_140088E90 tTmp(static_cast<String_140088E90&&>(*pA));
    pA->MoveFrom(*(String_140088E90*)pB);
    pB->MoveFrom(*(String_140088E90*)(&tTmp));
}
