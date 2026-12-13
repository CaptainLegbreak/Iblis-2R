extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Entry_140577E00
{
    void* p00;                              // 0x00
    void* pObject;                          // 0x08
    RefCount_0000000140847080* pRefCount;   // 0x10 (weak reference)
    char unk0x18[0x38 - 0x18];

    ~Entry_140577E00()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
};

struct Object_140577E00
{
    char unk0x00[0x38];
    Entry_140577E00* pBegin;                // 0x38
    Entry_140577E00* pEnd;                  // 0x40
};

// Clears the entry vector: drops each entry's weak reference, then sets the end back to the start.
// 0x0000000140577E00
void sub_0000000140577E00(Object_140577E00* pThis)
{
    Entry_140577E00* pLast = pThis->pEnd;
    for (Entry_140577E00* pEntry = pThis->pBegin; pEntry != pLast; ++pEntry)
        pEntry->~Entry_140577E00();
    pThis->pEnd = pThis->pBegin;
}
