union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A 56-byte entry the visitor fills.
struct Entry_140957450
{
    char aData[0x38];
};

// The object a tagged slot holds, inline or on the heap; slot 1 visits one entry.
struct Held_140957450
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Visit(void** ppKey, Entry_140957450* pEntry, void** ppValue, void** ppState);
};

__forceinline Held_140957450* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_140957450*)(pTagged->nValue & ~1ull) : (Held_140957450*)pTagged;
}

// The tagged slot's inline destructor: destroys the held object, then resets the slot.
__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140957450* pHeld = GetHeld(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct Object_140957450
{
    char aPad00[0x18];
    void* apKeys[3];                 // 0x18
    Entry_140957450 aEntries[3];     // 0x30
    void* apValues[3];               // 0xD8
};

// Hands the three entries to the held visitor, then destroys it.
// 0x0000000140957450
void sub_0000000140957450(Object_140957450* pThis, Tagged14005F1C0* pTagged)
{
    void* pState = nullptr;
    for (int i = 0; (unsigned int)i < 3; ++i)
    {
        GetHeld(pTagged)->Visit(&pThis->apKeys[i], &pThis->aEntries[i], &pThis->apValues[i], &pState);
    }
    DestroyHeld(pTagged);
}
