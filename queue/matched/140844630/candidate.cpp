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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct SharedPtr_1404D9940;
struct Element_14084E460;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940
void sub_000000014084E460(Element_14084E460* pFirst, Element_14084E460* pLast);       // 0x000000014084E460
void Release(void* pObject);                                              // 0x00000001408DD330
// iblis: differs the pointer is tested and handed over in rcx here, as in 0x140533D10 and 0x140548490
struct SharedPtr_1404D9940
{
    void* pObject;
    void* pRep;
};
struct Element_14084E460
{
    char aUnk00[0x48];
};
struct Object_140844630
{
    char aUnk00[0x10];
    void* pChild;                         // 0x10
    char aUnk18[0x28];
    Element_14084E460* pElements;         // 0x40
    unsigned long long nElements;         // 0x48
    long long nElementCapacity;           // 0x50
    char aUnk58[0x120];
    SharedPtr_1404D9940* pShared;         // 0x178
    unsigned long long nShared;           // 0x180
    long long nSharedCapacity;            // 0x188
};
// 0x0000000140844630
void sub_0000000140844630(Object_140844630* pThis)
{
    sub_00000001404D9940(pThis->pShared, pThis->pShared + pThis->nShared);
    if (pThis->nSharedCapacity >= 0)
    {
        void* pMemory = pThis->pShared;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pShared = nullptr;
    }
    sub_000000014084E460(pThis->pElements, pThis->pElements + pThis->nElements);
    if (pThis->nElementCapacity >= 0)
    {
        void* pMemory = pThis->pElements;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pElements = nullptr;
    }
    if (pThis->pChild)
        Release(pThis->pChild);
}
