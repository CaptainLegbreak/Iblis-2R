#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1402201C0
{
    void* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10, negative: the memory isn't the array's own
};
void sub_00000001402201C0(Array_1402201C0* pThis, Array_1402201C0* pOther);   // 0x00000001402201C0

struct Array_140208280
{
    void* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10, negative: the memory isn't the array's own
};
void sub_0000000140208280(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280

struct First_1402755C0 : Array_1402201C0
{
    First_1402755C0(First_1402755C0& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_00000001402201C0(this, &tOther);
    }
};

struct Second_1402755C0 : Array_140208280
{
    Second_1402755C0(Second_1402755C0& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_0000000140208280(this, &tOther);
    }
};

struct Entry_140209970
{
    First_1402755C0 tFirst;                            // +0x00
    Second_1402755C0 tSecond;                          // +0x18

    Entry_140209970(Entry_140209970& tOther) : tFirst(tOther.tFirst), tSecond(tOther.tSecond) {}
};
void sub_0000000140209970(Entry_140209970* pFirst, Entry_140209970* pLast);   // 0x0000000140209970

struct Array_1402755C0
{
    Entry_140209970* pData;                            // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10, negative: the memory isn't the array's own
};

// Moves the array's entries to new storage, destroys what is left of them and frees the old memory.
// 0x00000001402755C0
void sub_00000001402755C0(Array_1402755C0* pArray, Entry_140209970* pTo)
{
    Entry_140209970* const pEnd = pArray->pData + pArray->nSize;
    for (Entry_140209970* p = pArray->pData; p != pEnd; ++p, ++pTo)
        new (pTo) Entry_140209970(*p);
    sub_0000000140209970(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        Entry_140209970* const pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
