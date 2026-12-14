struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

void sub_0000000140548190(void* pFirst, void* pLast);   // 0x0000000140548190

struct Element_140839080
{
    char aData[0x10];
};

struct Vector_140839080
{
    Element_140839080* pBegin;      // 0x00
    Element_140839080* pEnd;        // 0x08
    Element_140839080* pCapacity;   // 0x10
};

// Destroys and frees the current storage, then adopts pNew holding nSize of nCapacity elements.
// 0x0000000140839080
void sub_0000000140839080(Vector_140839080* pThis, Element_140839080* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    if (pThis->pBegin)
    {
        sub_0000000140548190(pThis->pBegin, pThis->pEnd);
        Element_140839080* pStorage = pThis->pBegin;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
    }
    pThis->pBegin = pNew;
    pThis->pEnd = pNew + nSize;
    pThis->pCapacity = pNew + nCapacity;
}
