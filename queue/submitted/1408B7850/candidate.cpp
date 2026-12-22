struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408B7850
{
    char aData[12];
};

struct Vector_1408B7850
{
    Element_1408B7850* pFirst;             // 0x00
    Element_1408B7850* pLast;              // 0x08
    Element_1408B7850* pEnd;               // 0x10
};

// Takes over a buffer of 12-byte elements: frees the old storage, then points the vector at the new one with its
// size and capacity.
// 0x00000001408B7850
void sub_00000001408B7850(Vector_1408B7850* pThis, Element_1408B7850* pBuffer, unsigned long long nSize, unsigned long long nCapacity)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        Element_1408B7850* pOld = pThis->pFirst;
        if (pOld)
            sub_00000001406DC3E0()->Free(pOld);
        pThis->pFirst = pBuffer;
        pThis->pLast = pBuffer + nSize;
        Element_1408B7850* pEnd = pBuffer;
        pEnd += nCapacity;
        pThis->pEnd = pEnd;
    }();
}
