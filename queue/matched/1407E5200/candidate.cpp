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

// Destroys the object a tagged slot holds (inline, or on the heap when the low bit is set), then hands the slot to 0x14005EF70.
inline void DestroySlot_1407E5200(Tagged14005F1C0* pSlot)
{
    if (sub_0000000140064930_Object* pObject = pSlot->Get())
    {
        pObject->Destroy(0);
        sub_000000014005EF70(pSlot);
    }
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

struct Owner_1407E5200
{
    Array_14081A1F0 items;                      // 0x000
    char unk0x018[0x348 - 0x18];
    Tagged14005F1C0 slotB;            // 0x348
    char unk0x350[0x370 - 0x350];
    Tagged14005F1C0 slotA;            // 0x370
};

// Destroys the two tagged slots, then the array at the start.
// 0x00000001407E5200
void sub_00000001407E5200(Owner_1407E5200* pOwner)
{
    DestroySlot_1407E5200(&pOwner->slotA);
    DestroySlot_1407E5200(&pOwner->slotB);
    sub_000000014081A1F0(&pOwner->items);
}
