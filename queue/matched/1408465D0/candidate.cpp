struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Element_1408465D0
{
    char aData[40];
};

struct Vector_1408465D0
{
    Element_1408465D0* pFirst;             // 0x00
    Element_1408465D0* pLast;              // 0x08
    Element_1408465D0* pEnd;               // 0x10
};

// Takes over a buffer of 40-byte elements: frees the old storage, then points the vector at the new one with its
// size and capacity.
// 0x00000001408465D0
void sub_00000001408465D0(Vector_1408465D0* pThis, Element_1408465D0* pBuffer, unsigned long long nSize, unsigned long long nCapacity)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        Element_1408465D0* pOld = pThis->pFirst;
        if (pOld)
            sub_000000014066C7B0()->Free(pOld);
        pThis->pFirst = pBuffer;
        pThis->pLast = pBuffer + nSize;
        pThis->pEnd = pBuffer + nCapacity;
    }();
}
