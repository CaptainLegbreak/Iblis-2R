// 0x000000014052DE30: destroys a vector of 0x20-byte entries, releasing each entry's object.
struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
void Release(void* pObject);   // 0x00000001408AAD30
// iblis: differs the original passes the entry's object in rcx; other units declare it without parameters
struct Entry_14052DE30
{
    void* pObject;                        // 0x00
    char aData[0x18];
};
struct Vector_14052DE30
{
    Entry_14052DE30* pBegin;   // 0x00
    Entry_14052DE30* pEnd;   // 0x08
    Entry_14052DE30* pCapacity;   // 0x10
};
inline void DestroyRange_14052DE30(Entry_14052DE30* pFirst, Entry_14052DE30* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->pObject)
            Release(pFirst->pObject);
    }
}
// 0x000000014052DE30
void sub_000000014052DE30(Vector_14052DE30* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14052DE30(pVector->pBegin, pVector->pEnd);
        Entry_14052DE30* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
