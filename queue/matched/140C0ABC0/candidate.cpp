struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Object_140C0B380;
void sub_0000000140C0B380(Object_140C0B380* pObject);   // 0x0000000140C0B380

struct Element_140C0ABC0
{
    char aData[0x138];                      // 0x000
    bool bAlive;                            // 0x138
    char unk0x139[0x140 - 0x139];
};

struct Array_140C0ABC0
{
    Element_140C0ABC0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Destroys every element that holds a value, then frees the storage when the array owns it.
// 0x0000000140C0ABC0
void sub_0000000140C0ABC0(Array_140C0ABC0* pThis)
{
    Element_140C0ABC0* pEnd = pThis->pData + pThis->nCount;
    for (Element_140C0ABC0* pElement = pThis->pData; pElement != pEnd; ++pElement)
    {
        if (pElement->bAlive)
        {
            sub_0000000140C0B380((Object_140C0B380*)pElement);
        }
        pElement->bAlive = false;
    }
    if (pThis->nHandle >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
}
