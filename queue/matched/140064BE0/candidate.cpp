union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Array_140069CC0;
void sub_0000000140069CC0(Array_140069CC0* pArray);   // 0x0000000140069CC0

// The object an element's tagged slot holds, inline or on the heap.
struct Held_140064BE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

// The held object of a tagged slot: inline in the slot or on the heap.
inline Held_140064BE0* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_140064BE0*)(pTagged->nValue & ~1ull) : (Held_140064BE0*)pTagged;
}

// The tagged slot's inline destructor: destroys the held object, then resets the slot.
inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_140064BE0* pHeld = GetHeld(pTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

// A 40-byte element that starts with a tagged slot.
struct Element_140064BE0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aPad08[0x20];
};

struct Array_140064BE0
{
    Element_140064BE0* pData;   // 0x00
    unsigned long long nSize;   // 0x08
};

// Pops every element from the back, releasing and destroying each held object, then frees the array.
// 0x0000000140064BE0
void sub_0000000140064BE0(Array_140064BE0* pArray)
{
    while (pArray->nSize)
    {
        GetHeld(&pArray->pData[pArray->nSize - 1].tTagged)->Release();
        --pArray->nSize;
        DestroyHeld(&pArray->pData[pArray->nSize].tTagged);
    }
    sub_0000000140069CC0((Array_140069CC0*)pArray);
}
