struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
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

struct Element_140C08520
{
    char pad[0x30];
};

void sub_0000000140065FC0(Element_140C08520* pBegin, Element_140C08520* pEnd);   // 0x0000000140065FC0

struct Owner_140C08520
{
    void* pVtable;
    Buffer tItems;   // +0x08

    void Release();
};

// 0x0000000140C08520
void Owner_140C08520::Release()
{
    Element_140C08520* pBegin = (Element_140C08520*)tItems.pData;
    sub_0000000140065FC0(pBegin, pBegin + tItems.nCount);
    ReleaseBuffer(tItems);
}
