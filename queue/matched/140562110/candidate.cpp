
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Member_14006EFD0
{
    // 0x0000000140077120
    ~Member_14006EFD0();
    char pad[0x20];
};

struct Entry_140562110
{
    void* pKey;   // 0x00
    Member_14006EFD0 tValue;   // 0x08
};
struct Vector_140562110
{
    Entry_140562110* pBegin;   // 0x00
    Entry_140562110* pEnd;   // 0x08
    Entry_140562110* pCapacity;   // 0x10
};

inline void DestroyRange_140562110(Entry_140562110* pFirst, Entry_140562110* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->tValue.~Member_14006EFD0();
}

// Replaces the vector's storage: destroys the old entries, frees the old block and takes the new block with its
// size and capacity (counted in entries).
// 0x0000000140562110
void sub_0000000140562110(Vector_140562110* pVector, Entry_140562110* pNewData, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pVector->pBegin)
    {
        DestroyRange_140562110(pVector->pBegin, pVector->pEnd);
        Entry_140562110* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
    }
    pVector->pBegin = pNewData;
    pVector->pEnd = pNewData + nSize;
    pVector->pCapacity = pNewData + nCapacity;
}
