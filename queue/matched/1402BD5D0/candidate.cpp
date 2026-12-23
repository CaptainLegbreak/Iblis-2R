#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1402670A0
{
    void* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10, negative: the memory isn't the array's own
};
void sub_00000001402670A0(Array_1402670A0* pThis, Array_1402670A0* pOther);   // 0x00000001402670A0

struct Array_14024D5D0
{
    void* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10, negative: the memory isn't the array's own
};
void sub_000000014024D5D0(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0

struct First_1402BD5D0 : Array_1402670A0
{
    First_1402BD5D0(First_1402BD5D0& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_00000001402670A0(this, &tOther);
    }
};

struct Second_1402BD5D0 : Array_14024D5D0
{
    Second_1402BD5D0(Second_1402BD5D0& tOther)
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_000000014024D5D0(this, &tOther);
    }
};

struct Entry_14024ECE0
{
    First_1402BD5D0 tFirst;                            // +0x00
    Second_1402BD5D0 tSecond;                          // +0x18

    Entry_14024ECE0(Entry_14024ECE0& tOther) : tFirst(tOther.tFirst), tSecond(tOther.tSecond) {}
};
void sub_000000014024ECE0(Entry_14024ECE0* pFirst, Entry_14024ECE0* pLast);   // 0x000000014024ECE0

struct Array_1402BD5D0
{
    Entry_14024ECE0* pData;                            // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10, negative: the memory isn't the array's own
};

// Moves the array's entries to new storage, destroys what is left of them and frees the old memory.
// 0x00000001402BD5D0
void sub_00000001402BD5D0(Array_1402BD5D0* pArray, Entry_14024ECE0* pTo)
{
    Entry_14024ECE0* const pEnd = pArray->pData + pArray->nSize;
    for (Entry_14024ECE0* p = pArray->pData; p != pEnd; ++p, ++pTo)
        new (pTo) Entry_14024ECE0(*p);
    sub_000000014024ECE0(pArray->pData, pArray->pData + pArray->nSize);
    if (pArray->nCapacity >= 0)
    {
        Entry_14024ECE0* const pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
