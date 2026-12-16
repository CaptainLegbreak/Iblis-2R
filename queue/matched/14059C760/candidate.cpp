// 0x000000014059C760: destroys a vector of 0x20-byte entries, releasing each entry's object.
struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
void sub_000000014091C340(void* pObject);   // 0x000000014091C340
// iblis: differs the original passes the entry's object in rcx; other units declare it without parameters
struct Entry_14059C760
{
    void* pObject;                        // 0x00
    char aData[0x18];
};
struct Vector_14059C760
{
    Entry_14059C760* pBegin;   // 0x00
    Entry_14059C760* pEnd;   // 0x08
    Entry_14059C760* pCapacity;   // 0x10
};
inline void DestroyRange_14059C760(Entry_14059C760* pFirst, Entry_14059C760* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->pObject)
            sub_000000014091C340(pFirst->pObject);
    }
}
// 0x000000014059C760
void sub_000000014059C760(Vector_14059C760* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_14059C760(pVector->pBegin, pVector->pEnd);
        Entry_14059C760* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
