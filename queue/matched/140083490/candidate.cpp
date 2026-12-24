struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140083490
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};

// Inlined buffer destructor that leaves the pointer as it is.
inline void ReleaseBuffer_140083490(Buffer_140083490* pBuffer)
{
    if (!(pBuffer->nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Element_140083490
{
    char unk0x000[0x108];
};

void sub_0000000140085EA0(Element_140083490* pFirst, Element_140083490* pLast);   // 0x0000000140085EA0

struct Object_140083490
{
    Element_140083490* pElements;           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
    Buffer_140083490 buffer18;              // 0x18
};

// Destructor body: releases the buffer at +0x18, destroys the 0x108-byte elements, then frees their array and clears it.
// 0x0000000140083490
void sub_0000000140083490(Object_140083490* pThis)
{
    ReleaseBuffer_140083490(&pThis->buffer18);
    sub_0000000140085EA0(pThis->pElements, pThis->pElements + pThis->nCount);
    if (!(pThis->nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = pThis->pElements;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pElements = nullptr;
    }
}
