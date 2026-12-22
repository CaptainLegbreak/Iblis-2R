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

struct Element_1405381C0
{
    char unk0x00[0x18];
};
void sub_00000001405381C0(Element_1405381C0* pFirst, Element_1405381C0* pLast);   // 0x00000001405381C0
inline void ReleaseBuffer(Buffer& buffer)
{
    Element_1405381C0* pElements = (Element_1405381C0*)buffer.pData;
    sub_00000001405381C0(pElements, pElements + buffer.nCount);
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

struct Owner_140704D10
{
    Buffer tFirst;    // +0x00
    char pad18[0xA0];
    Buffer tSecond;   // +0xB8

    void Clear();
};

// 0x0000000140704D10
void Owner_140704D10::Clear()
{
    ReleaseBuffer(tSecond);
    FreeBuffer(tFirst);
}
