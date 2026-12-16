struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// An element holding a polymorphic object in a small-buffer slot.
struct Element_140069CC0
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char pad08[0x20];
};

// An array of those elements whose block is owned while the capacity is not negative.
struct Array_140069CC0
{
    Element_140069CC0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

// Destroys every element's held object, then frees the owned block.
// 0x0000000140069CC0
void sub_0000000140069CC0(Array_140069CC0* pArray)
{
    Element_140069CC0* pElement = pArray->pData;
    Element_140069CC0* pEnd = pElement + pArray->nCount;
    for (; pElement != pEnd; ++pElement)
    {
        if (sub_0000000140069E80_Object* pHeld = pElement->tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&pElement->tSlot);
        }
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = 0;
    }
}
