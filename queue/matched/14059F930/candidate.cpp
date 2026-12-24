
#include <intrin.h>

struct RefCount_14059F930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();      // 0x10
    virtual void DeleteThis();   // 0x18
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// An entry holding a weak reference.
struct Entry_14059F930
{
    void* pObject;                  // 0x00
    RefCount_14059F930* pRep;       // 0x08
    char unk0x10[0x20];

    ~Entry_14059F930()
    {
        RefCount_14059F930* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct EntryArray_14059F930
{
    Entry_14059F930* pData;         // 0x00
    unsigned long long nSize;       // 0x08

    Entry_14059F930* begin() { return pData; }
    Entry_14059F930* end() { return pData + nSize; }
};

// Destroys every entry (dropping its weak reference) and empties the array; the buffer is kept.
// 0x000000014059F930
void sub_000000014059F930(EntryArray_14059F930* pArray)
{
    for (Entry_14059F930& entry : *pArray)
        entry.~Entry_14059F930();
    pArray->nSize = 0;
}
