// Frees the storage of every element's buffer, then the element array itself when it is owned.
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void ReleaseBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Element_0000000140B9D0B0
{
    void* pKey;                       // 0x00
    Buffer tValues;                   // 0x08
    char unk0x20[0x30 - 0x20];
};

// 0x0000000140B9D0B0
void sub_0000000140B9D0B0(Buffer* pThis)
{
    Element_0000000140B9D0B0* pFirst = static_cast<Element_0000000140B9D0B0*>(pThis->pData);
    Element_0000000140B9D0B0* pLast = pFirst + pThis->nCount;
    for (; pFirst != pLast; ++pFirst)
    {
        FreeBuffer(pFirst->tValues);
    }
    ReleaseBuffer(*pThis);
}
