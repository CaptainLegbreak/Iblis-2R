struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct SharedPtr_1404D9940;
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Element_1407C7EC0
{
    char aData[0x10];
};

struct Vector_1407C7EC0
{
    Element_1407C7EC0* pBegin;      // 0x00
    Element_1407C7EC0* pEnd;        // 0x08
    Element_1407C7EC0* pCapacity;   // 0x10
};

// Destroys and frees the current storage, then adopts pNew holding nSize of nCapacity elements.
// 0x00000001407C7EC0
void sub_00000001407C7EC0(Vector_1407C7EC0* pThis, Element_1407C7EC0* pNew, unsigned long long nSize, unsigned long long nCapacity)
{ Vector_1407C7EC0*& l_pThis = pThis;
    if (l_pThis->pBegin)
    {
        sub_00000001404D9940((SharedPtr_1404D9940*)l_pThis->pBegin, (SharedPtr_1404D9940*)l_pThis->pEnd);
        Element_1407C7EC0* pStorage = l_pThis->pBegin;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
    }
    l_pThis->pBegin = pNew;
    l_pThis->pEnd = pNew + nSize;
    l_pThis->pCapacity = pNew + nCapacity;
}
