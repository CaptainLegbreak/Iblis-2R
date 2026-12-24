struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Object_140B906B0;
void sub_0000000140B906B0(Object_140B906B0* pObject);   // 0x0000000140B906B0

struct Element_140B8FEF0
{
    char aData[0x138];                      // 0x000
    bool bAlive;                            // 0x138
    char unk0x139[0x140 - 0x139];
};

struct Array_140B8FEF0
{
    Element_140B8FEF0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Destroys every element that holds a value, then frees the storage when the array owns it.
// 0x0000000140B8FEF0
void sub_0000000140B8FEF0(Array_140B8FEF0* pThis)
{
    Element_140B8FEF0* pEnd = pThis->pData + pThis->nCount;
    for (Element_140B8FEF0* pElement = pThis->pData; pElement != pEnd; ++pElement)
    {
        if (pElement->bAlive)
        {
            sub_0000000140B906B0((Object_140B906B0*)pElement);
        }
        pElement->bAlive = false;
    }
    if (pThis->nHandle >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
}
