struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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
        sub_0000000140BB4BD0()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct Element_140C83EB0
{
    char pad[0x30];
};

void sub_0000000140C95810(Element_140C83EB0* pBegin, Element_140C83EB0* pEnd);   // 0x0000000140C95810

struct Owner_140C83EB0
{
    void* pVtable;
    Buffer tItems;   // +0x08

    void Release();
};

// 0x0000000140C83EB0
void Owner_140C83EB0::Release()
{
    Element_140C83EB0* pBegin = (Element_140C83EB0*)tItems.pData;
    sub_0000000140C95810(pBegin, pBegin + tItems.nCount);
    ReleaseBuffer(tItems);
}
