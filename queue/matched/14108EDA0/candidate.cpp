
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// The object a tagged slot holds, inline or on the heap.
struct Held_14108EDA0
{
    virtual void Destroy(unsigned int nFlags);
};

inline Held_14108EDA0* GetHeld_14108EDA0(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_14108EDA0*)(pTagged->nValue & ~1ull) : (Held_14108EDA0*)pTagged;
}

// An optional 64-bit value (value and has-value flag), a small-buffer slot holding a polymorphic object, and a trailing value.
struct Record_14108EDA0
{
    long long nValue;                  // 0x00
    bool bHasValue;                    // 0x08
    Tagged14005F1C0 tSlot;             // 0x10
    char aSlotBuffer[0x20];            // 0x18
    unsigned long long nTail;          // 0x38

    Record_14108EDA0& operator=(const Record_14108EDA0& other);
};

// Room for the value while it is copied; it stays unset without one.
struct Copy_14108EDA0
{
    long long nValue;

    __forceinline Copy_14108EDA0() {}
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14108EDA0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Copy-assigns the record: the optional value, the slot (destroying what it held first) and the trailing value.
// 0x000000014108EDA0
Record_14108EDA0& Record_14108EDA0::operator=(const Record_14108EDA0& other)
{
    DroppedBuffer_14108EDA0(3);
    Copy_14108EDA0 tOther;
    if (other.bHasValue)
    {
        tOther.nValue = other.nValue;
        if (bHasValue)
        {
            nValue = tOther.nValue;
            goto Copied;
        }
    }
    if (other.bHasValue)
    {
        nValue = tOther.nValue;
        bHasValue = true;
    }
    else if (bHasValue)
        bHasValue = false;
Copied:
    if (Held_14108EDA0* pHeld = GetHeld_14108EDA0(&tSlot))
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&tSlot);
    }
    sub_000000014007FF80(&tSlot.nValue, &other.tSlot.nValue);
    nTail = other.nTail;
    return *this;
}
