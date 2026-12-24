struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Object_1401743D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy(int bFree);
};

struct Element_1401743D0
{
    void (*pfnManage)(int nOperation, Element_1401743D0* pSelf, Element_1401743D0* pOther);   // 0x00
    char aStorage[0x18];                                                                       // 0x08
    Object_1401743D0* pObject;                                                                 // 0x20
};

inline void DestroyElement_1401743D0(Element_1401743D0* pElement)
{
    Object_1401743D0* pObject = pElement->pObject;
    if (pObject)
    {
        Registry_14066C7B0* pAllocator = sub_000000014066C7B0();
        pObject->Destroy(0);
        pAllocator->Free(pObject);
    }
    pElement->pfnManage(2, pElement, 0);
}

// Destroys a range of 0x28-byte elements: frees each one's owned object, then lets its manager destroy the rest.
// 0x00000001401743D0
void sub_00000001401743D0(Element_1401743D0* pFirst, Element_1401743D0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        DestroyElement_1401743D0(pFirst);
}
