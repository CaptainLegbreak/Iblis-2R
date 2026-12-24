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
    ~Buffer()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_140601CB0
{
    unsigned char pad00[0x10];
    Buffer tBuffer;                         // 0x10
    unsigned char pad28[0x40 - 0x28];
};

struct Array_140601CB0
{
    Element_140601CB0* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    void Clear()
    {
        Element_140601CB0* pEnd = pData + nCount;
        for (Element_140601CB0* p = pData; p != pEnd; ++p)
            p->~Element_140601CB0();
        nCount = 0;
    }
};

struct Object_140601CB0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void OnCleared();               // slot 12 (+0x60)

    unsigned char pad08[0x88 - 0x08];
    Array_140601CB0 tElements;              // 0x88
};

// Destroys every element (each frees its owned buffer), empties the array and
// calls the object's notification at vtable slot 12.
// 0x0000000140601CB0
void sub_0000000140601CB0(Object_140601CB0* pThis)
{
    pThis->tElements.Clear();
    pThis->OnCleared();
}
