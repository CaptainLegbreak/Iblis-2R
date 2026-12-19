
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Member_140079D20
{
    // 0x0000000140085E30
    ~Member_140079D20();
    char pad[0x20];
};

struct Entry_1405D0CC0
{
    void* pKey;   // 0x00
    Member_140079D20 tValue;   // 0x08
};
struct Vector_1405D0CC0
{
    Entry_1405D0CC0* pBegin;   // 0x00
    Entry_1405D0CC0* pEnd;   // 0x08
    Entry_1405D0CC0* pCapacity;   // 0x10
};

inline void DestroyRange_1405D0CC0(Entry_1405D0CC0* pFirst, Entry_1405D0CC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->tValue.~Member_140079D20();
}

// Replaces the vector's storage: destroys the old entries, frees the old block and takes the new block with its
// size and capacity (counted in entries).
// 0x00000001405D0CC0
void sub_00000001405D0CC0(Vector_1405D0CC0* pVector, Entry_1405D0CC0* pNewData, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pVector->pBegin)
    {
        DestroyRange_1405D0CC0(pVector->pBegin, pVector->pEnd);
        Entry_1405D0CC0* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
    }
    pVector->pBegin = pNewData;
    pVector->pEnd = pNewData + nSize;
    pVector->pCapacity = pNewData + nCapacity;
}
