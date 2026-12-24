// Releases a vector of 40-byte entries: destroys each entry's value, frees the storage through the allocator, and leaves
// the vector empty.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

void Member_14006EFD0(char* pMember);   // 0x0000000140077120
// iblis: differs this caller passes only the object; the destructor reads no other argument

struct Entry_14052DC50
{
    void* pKey;   // 0x00
    char tValue[0x20];   // 0x08
};
struct Vector_14052DC50
{
    Entry_14052DC50* pBegin;   // 0x00
    Entry_14052DC50* pEnd;   // 0x08
    Entry_14052DC50* pCapacity;   // 0x10
};

inline void DestroyRange_14052DC50(Entry_14052DC50* pFirst, Entry_14052DC50* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        Member_14006EFD0(pFirst->tValue);
}

// 0x000000014052DC50
void sub_000000014052DC50(Vector_14052DC50* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DC50(pVector->pBegin, pVector->pEnd);
        Entry_14052DC50* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
