struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Owner_14090FC90
{
    ~Owner_14090FC90();   // 0x000000014090FC90
};

struct Element_140910D90
{
    char aData[0x180];
};

struct Array_140910D90
{
    Element_140910D90* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140910D90
void sub_0000000140910D90(Array_140910D90* pThis)
{
    Element_140910D90* pEnd = pThis->pData + pThis->nCount;
    for (Element_140910D90* pElement = pThis->pData; pElement != pEnd; ++pElement)
        ((Owner_14090FC90*)pElement)->~Owner_14090FC90();
    if (pThis->nHandle >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
}
