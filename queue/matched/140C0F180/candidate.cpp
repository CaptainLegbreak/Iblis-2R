struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Message_1406B87A0;
void sub_00000001406B87A0(Message_1406B87A0* pMessage);   // 0x00000001406B87A0

struct Element_140C0F180
{
    char aData[0x60];
};

struct Array_140C0F180
{
    Element_140C0F180* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140C0F180
void sub_0000000140C0F180(Array_140C0F180* pThis)
{
    Element_140C0F180* pEnd = pThis->pData + pThis->nCount;
    for (Element_140C0F180* pElement = pThis->pData; pElement != pEnd; ++pElement)
        sub_00000001406B87A0((Message_1406B87A0*)pElement);
    if (pThis->nHandle >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pData = 0;
    }
}
