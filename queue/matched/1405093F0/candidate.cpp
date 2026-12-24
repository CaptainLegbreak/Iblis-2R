extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Entry_1405093F0
{
    void* p00;                              // 0x00
    void* pObject;                          // 0x08
    RefCount_00000001407D5F40* pRefCount;   // 0x10 (weak reference)
    char unk0x18[0x38 - 0x18];

    ~Entry_1405093F0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
};

struct Object_1405093F0
{
    char unk0x00[0x38];
    Entry_1405093F0* pBegin;                // 0x38
    Entry_1405093F0* pEnd;                  // 0x40
};

// Clears the entry vector: drops each entry's weak reference, then sets the end back to the start.
// 0x00000001405093F0
void sub_00000001405093F0(Object_1405093F0* pThis)
{
    Entry_1405093F0* pLast = pThis->pEnd;
    for (Entry_1405093F0* pEntry = pThis->pBegin; pEntry != pLast; ++pEntry)
        pEntry->~Entry_1405093F0();
    pThis->pEnd = pThis->pBegin;
}
