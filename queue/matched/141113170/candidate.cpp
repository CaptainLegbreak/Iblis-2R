
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// The object a tagged slot holds, inline or on the heap.
struct Held_141113170
{
    virtual void Destroy(unsigned int nFlags);
};

inline Held_141113170* GetHeld_141113170(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_141113170*)(pTagged->nValue & ~1ull) : (Held_141113170*)pTagged;
}

// An optional 64-bit value (value and has-value flag), a small-buffer slot holding a polymorphic object, and a trailing value.
struct Record_141113170
{
    long long nValue;                  // 0x00
    bool bHasValue;                    // 0x08
    Tagged14005F1C0 tSlot;             // 0x10
    char aSlotBuffer[0x20];            // 0x18
    unsigned long long nTail;          // 0x38

    Record_141113170& operator=(const Record_141113170& other);
};

// Room for the value while it is copied; it stays unset without one.
struct Copy_141113170
{
    long long nValue;

    __forceinline Copy_141113170() {}
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_141113170(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Copy-assigns the record: the optional value, the slot (destroying what it held first) and the trailing value.
// 0x0000000141113170
Record_141113170& Record_141113170::operator=(const Record_141113170& other)
{
    DroppedBuffer_141113170(3);
    Copy_141113170 tOther;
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
    if (Held_141113170* pHeld = GetHeld_141113170(&tSlot))
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&tSlot);
    }
    sub_000000014008F8C0(&tSlot.nValue, &other.tSlot.nValue);
    nTail = other.nTail;
    return *this;
}
