struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Message_1407284A0;
void sub_00000001407284A0(Message_1407284A0* pMessage);   // 0x00000001407284A0

struct Element_140C8AAB0
{
    char aData[0x60];
};

struct Array_140C8AAB0
{
    Element_140C8AAB0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Destroys every element, then frees the storage when the array owns it.
// 0x0000000140C8AAB0
void sub_0000000140C8AAB0(Array_140C8AAB0* pThis)
{
    Element_140C8AAB0* pEnd = pThis->pData + pThis->nCount;
    for (Element_140C8AAB0* pElement = pThis->pData; pElement != pEnd; ++pElement)
        sub_00000001407284A0((Message_1407284A0*)pElement);
    if (pThis->nHandle >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = 0;
    }
}
