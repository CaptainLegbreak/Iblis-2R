union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_000000014178E778[];   // 0x000000014178E778

// The object a slot holds, inline or on the heap.
struct Held_140C32000
{
    virtual void Destroy(unsigned int nFlags);
};

// The 24-byte value this slot type holds.
struct Value_140C32000
{
    unsigned long long n00;
    unsigned long long n08;
    unsigned long long n10;
};

// A type-erased value: a held object inline (its vptr is the first word) or, with the low bit set, on the heap;
// the word 1 means empty.
struct Any_140C32000
{
    union
    {
        Tagged14005F1C0 tTagged;            // 0x00
        void** pInlineVtbl;
    };
    Value_140C32000 tInline;                // 0x08
    char aPad20[0x08];

    Any_140C32000() { tTagged.nValue = 1; }
    explicit Any_140C32000(const Value_140C32000& tValue)
    {
        pInlineVtbl = g_000000014178E778;
        tInline = tValue;
    }
    struct Steal {};
    Any_140C32000(Any_140C32000& tOther, Steal)
    {
        sub_000000014008F8C0(&tTagged.nValue, &tOther.tTagged.nValue);
    }
    Any_140C32000(const Any_140C32000& tOther)
    {
        tTagged.nValue = 1;
        sub_000000014008F8C0(&tTagged.nValue, &tOther.tTagged.nValue);
    }
    Held_140C32000* GetHeld() { return tTagged.bHeap ? (Held_140C32000*)(tTagged.nValue & ~1ull) : (Held_140C32000*)&tTagged; }
    void Destroy()
    {
        Held_140C32000* pHeld = GetHeld();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
    ~Any_140C32000() { Destroy(); }

    Any_140C32000& Set(const Value_140C32000& tValue);
};

// Assigns a value: builds a copy holding it, then swaps it in (the old value is destroyed with the temporaries).
// 0x0000000140C32000
Any_140C32000& Any_140C32000::Set(const Value_140C32000& tValue)
{
    Any_140C32000 tCopy(static_cast<const Any_140C32000&>(Any_140C32000(tValue)));
    {
        Any_140C32000 tOld(*this, Steal());
        Destroy();
        sub_000000014008F8C0(&tTagged.nValue, &tCopy.tTagged.nValue);
    }
    return *this;
}
