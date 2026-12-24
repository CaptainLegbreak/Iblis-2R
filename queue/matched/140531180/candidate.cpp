struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pPtr);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
    void* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    long long nCapacity;            // 0x10
    char aBuffer[0x40];             // 0x18

    String_14007A040(String_14007A040&& other) noexcept;   // 0x00000001404B0A80
    ~String_14007A040()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};


struct Pool_140531180
{
    char aPad[0x38];
    String_14007A040* pElements;     // 0x38
};

// 0x0000000140531180
void sub_0000000140531180(Pool_140531180* pPool, unsigned long long nIndexA, unsigned long long nIndexB)
{
    String_14007A040* pA = &pPool->pElements[nIndexA];
    String_14007A040* pB = &pPool->pElements[nIndexB];
    String_14007A040 tTmp(static_cast<String_14007A040&&>(*pA));
    pA->MoveFrom(*(String_14007A040*)pB);
    pB->MoveFrom(*(String_14007A040*)(&tTmp));
}
