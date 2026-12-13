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

struct Element_140C83E50
{
    char pad[0x30];
};

void sub_000000014006B7E0(Element_140C83E50* pBegin, Element_140C83E50* pEnd);   // 0x000000014006B7E0

struct Owner_140C83E50
{
    void* pVtable;
    Buffer tItems;   // +0x08

    void Release();
};

// 0x0000000140C83E50
void Owner_140C83E50::Release()
{
    Element_140C83E50* pBegin = (Element_140C83E50*)tItems.pData;
    sub_000000014006B7E0(pBegin, pBegin + tItems.nCount);
    ReleaseBuffer(tItems);
}
