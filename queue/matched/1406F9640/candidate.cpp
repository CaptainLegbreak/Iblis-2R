struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Element_1406F9640
{
    Buffer tName;                   // 0x00
    char unk0x18[0xB0];
};

struct Vector_1406F9640
{
    Element_1406F9640* pBegin;      // 0x00
    Element_1406F9640* pEnd;        // 0x08
    Element_1406F9640* pCapacity;   // 0x10
};

inline void DestroyRange_1406F9640(Element_1406F9640* pFirst, Element_1406F9640* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        FreeBuffer(pFirst->tName);
}

// Releases a vector of 0xC8-byte elements: frees each element's owned buffer, frees the storage, and leaves the
// vector empty.
// 0x00000001406F9640
void sub_00000001406F9640(Vector_1406F9640* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_1406F9640(pVector->pBegin, pVector->pEnd);
        Element_1406F9640* pStorage = pVector->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
