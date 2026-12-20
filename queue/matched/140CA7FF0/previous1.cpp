extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140CA7FF0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();         // 0x10
    virtual void DeleteThis();      // 0x18
    long volatile nUses;            // 0x08
    long volatile nWeaks;           // 0x0C
};

struct Entry_140CA7FF0
{
    void* pObject;                  // 0x00
    RefCount_140CA7FF0* pCount;     // 0x08

    ~Entry_140CA7FF0()
    {
        RefCount_140CA7FF0* pRep = pCount;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Queue_140CA7FF0
{
    Entry_140CA7FF0** ppMap;        // 0x00
    unsigned long long nMapSize;    // 0x08
    unsigned long long nOffset;     // 0x10
    unsigned long long nSize;       // 0x18
};

// 0x0000000140CA7FF0
void sub_0000000140CA7FF0(Queue_140CA7FF0* pThis)
{
    unsigned long long nOffset = pThis->nOffset;
    Entry_140CA7FF0* pEntry = &pThis->ppMap[(nOffset >> 3) & (pThis->nMapSize - 1)][nOffset & 7];
    pEntry->~Entry_140CA7FF0();
    --pThis->nSize;
    ++pThis->nOffset;
}
