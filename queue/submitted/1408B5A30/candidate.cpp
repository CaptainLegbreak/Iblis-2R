// Releases an object's two owned arrays (shared pointers at +0x178, 0x48-byte elements at +0x40), then the
// object at +0x10.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct SharedPtr_140548190;
struct Element_1408BF960;
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190
void sub_00000001408BF960(Element_1408BF960* pFirst, Element_1408BF960* pLast);       // 0x00000001408BF960
void sub_000000014094EC60(void* pObject);                                              // 0x000000014094EC60
// iblis: differs the pointer is tested and handed over in rcx here, as in 0x1405A2640 and 0x1405B6F60
struct SharedPtr_140548190
{
    void* pObject;
    void* pRep;
};
struct Element_1408BF960
{
    char aUnk00[0x48];
};
struct Object_1408B5A30
{
    char aUnk00[0x10];
    void* pChild;                         // 0x10
    char aUnk18[0x28];
    Element_1408BF960* pElements;         // 0x40
    unsigned long long nElements;         // 0x48
    long long nElementCapacity;           // 0x50
    char aUnk58[0x120];
    SharedPtr_140548190* pShared;         // 0x178
    unsigned long long nShared;           // 0x180
    long long nSharedCapacity;            // 0x188
};
// 0x00000001408B5A30
void sub_00000001408B5A30(Object_1408B5A30* pThis)
{
    sub_0000000140548190(pThis->pShared, pThis->pShared + pThis->nShared);
    if (pThis->nSharedCapacity >= 0)
    {
        void* pMemory = pThis->pShared;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pShared = nullptr;
    }
    sub_00000001408BF960(pThis->pElements, pThis->pElements + pThis->nElements);
    if (pThis->nElementCapacity >= 0)
    {
        void* pMemory = pThis->pElements;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pElements = nullptr;
    }
    if (pThis->pChild)
        sub_000000014094EC60(pThis->pChild);
}
