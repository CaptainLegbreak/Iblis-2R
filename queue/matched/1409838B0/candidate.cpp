struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Owner_140982910
{
    ~Owner_140982910();   // 0x0000000140982910
};

struct Element_1409838B0
{
    char aData[0x180];
};

struct Array_1409838B0
{
    Element_1409838B0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x00000001409838B0
void sub_00000001409838B0(Array_1409838B0* pThis)
{
    Element_1409838B0* pEnd = pThis->pData + pThis->nCount;
    for (Element_1409838B0* pElement = pThis->pData; pElement != pEnd; ++pElement)
        ((Owner_140982910*)pElement)->~Owner_140982910();
    if (pThis->nHandle >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
}
