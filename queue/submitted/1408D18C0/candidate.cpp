union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_1408D18C0
{
    virtual void Destroy(unsigned int nFlags);
};

// The tagged slot's inline destructor: destroys the held object (inline or on the heap), then resets the slot.
__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_1408D18C0* pHeld = pTagged->bHeap ? (Held_1408D18C0*)(pTagged->nValue & ~1ull) : (Held_1408D18C0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

// A 48-byte element: a key, then a tagged slot.
struct Element_1408D18C0
{
    unsigned long long nKey;   // 0x00
    Tagged14005F1C0 tTagged;   // 0x08
    char aPad10[0x20];
};

// A repeated field of elements: its storage, count and capacity.
struct Repeated_1408D18C0
{
    Element_1408D18C0* pData;  // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
};

// Destroys every element's held object, then empties the field.
// 0x00000001408D18C0
void sub_00000001408D18C0(Repeated_1408D18C0* pRepeated)
{
    for (Element_1408D18C0* pElement = pRepeated->pData, *pEnd = pRepeated->pData + pRepeated->nSize; pElement != pEnd; ++pElement)
    {
        DestroyHeld(&pElement->tTagged);
    }
    pRepeated->nSize = 0;
}
