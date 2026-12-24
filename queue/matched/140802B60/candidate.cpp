struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    sub_0000000140064930_Object* Get()
    {
        return bHeap ? (sub_0000000140064930_Object*)(nValue & ~1ull) : (sub_0000000140064930_Object*)this;
    }
};
void sub_000000014005EF70(Tagged14005F1C0* pSlot);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// Destroys the object a tagged slot holds (inline, or on the heap when the low bit is set), then moves another slot's in.
inline void MoveSlot_140802B60(Tagged14005F1C0* pSlot, Tagged14005F1C0* pFrom)
{
    if (sub_0000000140064930_Object* pObject = pSlot->Get())
    {
        pObject->Destroy(0);
        sub_000000014005EF70(pSlot);
    }
    sub_000000014007FF80(&pSlot->nValue, &pFrom->nValue);
}

struct Element_14081A1F0;
struct Array_14081A1F0
{
    Element_14081A1F0* pData;                   // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_000000014081A1F0(Array_14081A1F0* pArray);   // 0x000000014081A1F0
void sub_000000014081B400(Array_14081A1F0* pArray, Array_14081A1F0* pFrom);   // 0x000000014081B400

struct Owner_1407E5200
{
    Array_14081A1F0 items;                      // 0x000
    char unk0x018[0x348 - 0x18];
    Tagged14005F1C0 slotB;                      // 0x348
    char unk0x350[0x370 - 0x350];
    Tagged14005F1C0 slotA;                      // 0x370
};

// Move assignment: takes the other object's array and its two callables.
// 0x0000000140802B60
Owner_1407E5200* sub_0000000140802B60(Owner_1407E5200* pTo, Owner_1407E5200* pFrom)
{
    if (&pTo->items != &pFrom->items)
    {
        sub_000000014081A1F0(&pTo->items);
        sub_000000014081B400(&pTo->items, &pFrom->items);
    }
    MoveSlot_140802B60(&pTo->slotB, &pFrom->slotB);
    MoveSlot_140802B60(&pTo->slotA, &pFrom->slotA);
    return pTo;
}
