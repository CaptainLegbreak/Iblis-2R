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

struct Element_1404C9920
{
    char unk0x00[0x18];
};
void sub_00000001404C9920(Element_1404C9920* pFirst, Element_1404C9920* pLast);   // 0x00000001404C9920
inline void ReleaseBuffer(Buffer& buffer)
{
    Element_1404C9920* pElements = (Element_1404C9920*)buffer.pData;
    sub_00000001404C9920(pElements, pElements + buffer.nCount);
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

struct Owner_1406950C0
{
    Buffer tFirst;    // +0x00
    char pad18[0xA0];
    Buffer tSecond;   // +0xB8

    void Clear();
};

// 0x00000001406950C0
void Owner_1406950C0::Clear()
{
    ReleaseBuffer(tSecond);
    FreeBuffer(tFirst);
}
