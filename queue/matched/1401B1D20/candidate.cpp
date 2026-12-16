struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Object_1401B1D20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy(int bFree);
};

struct Element_1401B1D20
{
    void (*pfnManage)(int nOperation, Element_1401B1D20* pSelf, Element_1401B1D20* pOther);   // 0x00
    char aStorage[0x18];                                                                       // 0x08
    Object_1401B1D20* pObject;                                                                 // 0x20
};

inline void DestroyElement_1401B1D20(Element_1401B1D20* pElement)
{
    Object_1401B1D20* pObject = pElement->pObject;
    if (pObject)
    {
        IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
        pObject->Destroy(0);
        pAllocator->Free(pObject);
    }
    pElement->pfnManage(2, pElement, 0);
}

// Destroys a range of 0x28-byte elements: frees each one's owned object, then lets its manager destroy the rest.
// 0x00000001401B1D20
void sub_00000001401B1D20(Element_1401B1D20* pFirst, Element_1401B1D20* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        DestroyElement_1401B1D20(pFirst);
}
