union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A 56-byte entry the visitor fills.
struct Entry_1409CA060
{
    char aData[0x38];
};

// The object a tagged slot holds, inline or on the heap; slot 1 visits one entry.
struct Held_1409CA060
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Visit(void** ppKey, Entry_1409CA060* pEntry, void** ppValue, void** ppState);
};

__forceinline Held_1409CA060* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_1409CA060*)(pTagged->nValue & ~1ull) : (Held_1409CA060*)pTagged;
}

// The tagged slot's inline destructor: destroys the held object, then resets the slot.
__forceinline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_1409CA060* pHeld = GetHeld(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Object_1409CA060
{
    char aPad00[0x18];
    void* apKeys[3];                 // 0x18
    Entry_1409CA060 aEntries[3];     // 0x30
    void* apValues[3];               // 0xD8
};

// Hands the three entries to the held visitor, then destroys it.
// 0x00000001409CA060
void sub_00000001409CA060(Object_1409CA060* pThis, Tagged14005F1C0* pTagged)
{
    void* pState = nullptr;
    for (int i = 0; (unsigned int)i < 3; ++i)
    {
        GetHeld(pTagged)->Visit(&pThis->apKeys[i], &pThis->aEntries[i], &pThis->apValues[i], &pState);
    }
    DestroyHeld(pTagged);
}
