union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Array_140064770;
void sub_0000000140064770(Array_140064770* pArray);   // 0x0000000140064770

// The object an element's tagged slot holds, inline or on the heap.
struct Held_14005FCE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

// The held object of a tagged slot: inline in the slot or on the heap.
inline Held_14005FCE0* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_14005FCE0*)(pTagged->nValue & ~1ull) : (Held_14005FCE0*)pTagged;
}

// The tagged slot's inline destructor: destroys the held object, then resets the slot.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_14005FCE0* pHeld = GetHeld(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

// A 40-byte element that starts with a tagged slot.
struct Element_14005FCE0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aPad08[0x20];
};

struct Array_14005FCE0
{
    Element_14005FCE0* pData;   // 0x00
    unsigned long long nSize;   // 0x08
};

// Pops every element from the back, releasing and destroying each held object, then frees the array.
// 0x000000014005FCE0
void sub_000000014005FCE0(Array_14005FCE0* pArray)
{
    while (pArray->nSize)
    {
        GetHeld(&pArray->pData[pArray->nSize - 1].tTagged)->Release();
        --pArray->nSize;
        DestroyHeld(&pArray->pData[pArray->nSize].tTagged);
    }
    sub_0000000140064770((Array_140064770*)pArray);
}
