struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1407C3CD0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void FreeBuffer_1407C3CD0(Buffer_1407C3CD0& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Element_1407C3CD0
{
    char _unk0x00[0x8];
    Buffer_1407C3CD0 tBuffer;   // 0x08
    char _unk0x20[0xA0];
};

// Destroys a range of elements.
// 0x00000001407C3CD0
void sub_00000001407C3CD0(Element_1407C3CD0* pFirst, Element_1407C3CD0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        FreeBuffer_1407C3CD0(pFirst->tBuffer);
}
