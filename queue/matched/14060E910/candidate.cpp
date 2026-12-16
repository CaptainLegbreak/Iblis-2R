extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14060E910
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// An entry holding a weak reference.
struct Entry_14060E910
{
    void* pObject;                  // 0x00
    RefCount_14060E910* pRep;       // 0x08
    char unk0x10[0x20];

    ~Entry_14060E910()
    {
        RefCount_14060E910* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct EntryArray_14060E910
{
    Entry_14060E910* pData;         // 0x00
    unsigned long long nSize;       // 0x08

    Entry_14060E910* begin() { return pData; }
    Entry_14060E910* end() { return pData + nSize; }
};

// Destroys every entry (dropping its weak reference) and empties the array; the buffer is kept.
// 0x000000014060E910
void sub_000000014060E910(EntryArray_14060E910* pArray)
{
    for (Entry_14060E910& entry : *pArray)
        entry.~Entry_14060E910();
    pArray->nSize = 0;
}
