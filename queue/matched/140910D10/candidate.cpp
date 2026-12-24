struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Owner_14090FD70
{
    ~Owner_14090FD70();   // 0x000000014090FD70
};

struct Element_140910D10
{
    char aData[0x180];
};

struct Array_140910D10
{
    Element_140910D10* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140910D10
void sub_0000000140910D10(Array_140910D10* pThis)
{
    Element_140910D10* pEnd = pThis->pData + pThis->nCount;
    for (Element_140910D10* pElement = pThis->pData; pElement != pEnd; ++pElement)
        ((Owner_14090FD70*)pElement)->~Owner_14090FD70();
    if (pThis->nHandle >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
}
