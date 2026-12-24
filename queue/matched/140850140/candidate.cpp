struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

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
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Element_140850140
{
    Buffer tName;                   // 0x00
    char unk0x18[0xA0];
};

struct Vector_140850140
{
    Element_140850140* pBegin;      // 0x00
    Element_140850140* pEnd;        // 0x08
    Element_140850140* pCapacity;   // 0x10
};

inline void DestroyRange_140850140(Element_140850140* pFirst, Element_140850140* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        FreeBuffer(pFirst->tName);
}

// Releases a vector of 0xB8-byte elements: frees each element's owned buffer, frees the storage, and leaves the
// vector empty.
// 0x0000000140850140
void sub_0000000140850140(Vector_140850140* pVector)
{
    if (pVector->pBegin)
    {
        DestroyRange_140850140(pVector->pBegin, pVector->pEnd);
        Element_140850140* pStorage = pVector->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pVector->pBegin = 0;
        pVector->pEnd = 0;
        pVector->pCapacity = 0;
    }
}
