// Releases a vector of 40-byte entries: destroys each entry's value, frees the storage through the allocator, and leaves
// the vector empty.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

void sub_0000000140085E30(char* pMember);   // 0x0000000140085E30
// iblis: differs this caller passes only the object; the destructor reads no other argument

struct Entry_14059C580
{
    void* pKey;   // 0x00
    char tValue[0x20];   // 0x08
};
struct Vector_14059C580
{
    Entry_14059C580* pBegin;   // 0x00
    Entry_14059C580* pEnd;   // 0x08
    Entry_14059C580* pCapacity;   // 0x10
};

inline void DestroyRange_14059C580(Entry_14059C580* pFirst, Entry_14059C580* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        sub_0000000140085E30(pFirst->tValue);
}

// 0x000000014059C580
void sub_000000014059C580(Vector_14059C580* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C580(pVector->pBegin, pVector->pEnd);
        Entry_14059C580* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
