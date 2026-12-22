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
void sub_000000014005F1C0(Tagged14005F1C0* pSlot);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// Destroys the object a tagged slot holds (inline, or on the heap when the low bit is set), then moves another slot's in.
inline void MoveSlot_140873DA0(Tagged14005F1C0* pSlot, Tagged14005F1C0* pFrom)
{
    if (sub_0000000140069E80_Object* pObject = pSlot->Get())
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(pSlot);
    }
    sub_000000014008F8C0(&pSlot->nValue, &pFrom->nValue);
}

struct Element_14088B5F0;
struct Array_14088B5F0
{
    Element_14088B5F0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014088B5F0(Array_14088B5F0* pArray);   // 0x000000014088B5F0
void sub_000000014088C800(Array_14088B5F0* pArray, Array_14088B5F0* pFrom);   // 0x000000014088C800

struct Owner_1408563B0
{
    Array_14088B5F0 items;                      // 0x000
    char unk0x018[0x348 - 0x18];
    Tagged14005F1C0 slotB;                      // 0x348
    char unk0x350[0x370 - 0x350];
    Tagged14005F1C0 slotA;                      // 0x370
};

// Move assignment: takes the other object's array and its two callables.
// 0x0000000140873DA0
Owner_1408563B0* sub_0000000140873DA0(Owner_1408563B0* pTo, Owner_1408563B0* pFrom)
{
    if (&pTo->items != &pFrom->items)
    {
        sub_000000014088B5F0(&pTo->items);
        sub_000000014088C800(&pTo->items, &pFrom->items);
    }
    MoveSlot_140873DA0(&pTo->slotB, &pFrom->slotB);
    MoveSlot_140873DA0(&pTo->slotA, &pFrom->slotA);
    return pTo;
}
