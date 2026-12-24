// Destroys the 0x130-byte elements in [pFirst, pLast): frees each one's owned buffer, then releases its item.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void Release(void* pItem);   // 0x00000001408AAD30
// iblis: differs the item is passed in rcx

struct Element_00000001404D98D0
{
    void* pItem;                 // 0x00
    unsigned char pad08[0x10];
    void* pData;                 // 0x18
    unsigned long long nCount;   // 0x20
    long long nCapacity;         // 0x28, negative: storage not owned
    unsigned char pad30[0x100];
};

// 0x00000001404D98D0
void sub_00000001404D98D0(Element_00000001404D98D0* pFirst, Element_00000001404D98D0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pMemory = pFirst->pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        if (pFirst->pItem)
            Release(pFirst->pItem);
    }
}
