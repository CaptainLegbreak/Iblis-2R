// Destroys the object held by a small-buffer holder (inline, or on the heap when the low bit of the first word is
// set), then releases the holder's storage. Here the holder sits at +0x10 of its owner.

struct HeldObject
{
    virtual ~HeldObject();
};

union SmallObjectHolder
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

void sub_000000014005F1C0(SmallObjectHolder* pHolder);   // 0x000000014005F1C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct HolderOwner_14112EA20
{
    void* pVtbl;                    // 0x00
    unsigned long long nPad;        // 0x08
    SmallObjectHolder holder;       // 0x10
};

// 0x000000014112EA20
void sub_000000014112EA20(HolderOwner_14112EA20* pOwner)
{
    SmallObjectHolder* pHolder = &pOwner->holder;
    HeldObject* pObject = (pHolder->nFlags & 1) ? (HeldObject*)(pHolder->nStorage & ~1ull) : (HeldObject*)pHolder;
    if (pObject)
    {
        pObject->~HeldObject();
        sub_000000014005F1C0(pHolder);
    }
}
