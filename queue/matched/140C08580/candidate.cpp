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

struct Element_140C08580
{
    char pad[0x30];
};

void sub_0000000140C19EE0(Element_140C08580* pBegin, Element_140C08580* pEnd);   // 0x0000000140C19EE0

struct Owner_140C08580
{
    void* pVtable;
    Buffer tItems;   // +0x08

    void Release();
};

// 0x0000000140C08580
void Owner_140C08580::Release()
{
    Element_140C08580* pBegin = (Element_140C08580*)tItems.pData;
    sub_0000000140C19EE0(pBegin, pBegin + tItems.nCount);
    ReleaseBuffer(tItems);
}
