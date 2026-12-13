struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1400940E0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};

// Inlined buffer destructor that leaves the pointer as it is.
inline void ReleaseBuffer_1400940E0(Buffer_1400940E0* pBuffer)
{
    if (!(pBuffer->nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Element_1400940E0
{
    char unk0x000[0x108];
};

void sub_00000001400964F0(Element_1400940E0* pFirst, Element_1400940E0* pLast);   // 0x00000001400964F0

struct Object_1400940E0
{
    Element_1400940E0* pElements;           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
    Buffer_1400940E0 buffer18;              // 0x18
};

// Destructor body: releases the buffer at +0x18, destroys the 0x108-byte elements, then frees their array and clears it.
// 0x00000001400940E0
void sub_00000001400940E0(Object_1400940E0* pThis)
{
    ReleaseBuffer_1400940E0(&pThis->buffer18);
    sub_00000001400964F0(pThis->pElements, pThis->pElements + pThis->nCount);
    if (!(pThis->nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = pThis->pElements;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pElements = nullptr;
    }
}
