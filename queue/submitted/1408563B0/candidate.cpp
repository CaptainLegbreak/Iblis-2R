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

// Destroys the object a tagged slot holds (inline, or on the heap when the low bit is set), then hands the slot to 0x14005F1C0.
inline void DestroySlot_1408563B0(Tagged14005F1C0* pSlot)
{
    if (sub_0000000140069E80_Object* pObject = pSlot->Get())
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(pSlot);
    }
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

struct Owner_1408563B0
{
    Array_14088B5F0 items;                      // 0x000
    char unk0x018[0x348 - 0x18];
    Tagged14005F1C0 slotB;            // 0x348
    char unk0x350[0x370 - 0x350];
    Tagged14005F1C0 slotA;            // 0x370
};

// Destroys the two tagged slots, then the array at the start.
// 0x00000001408563B0
void sub_00000001408563B0(Owner_1408563B0* pOwner)
{
    DestroySlot_1408563B0(&pOwner->slotA);
    DestroySlot_1408563B0(&pOwner->slotB);
    sub_000000014088B5F0(&pOwner->items);
}
