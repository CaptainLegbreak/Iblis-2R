// Calls the held object (inline in the holder, or on the heap when the low bit of the first word is set) with
// a zero and the tail of the holder.

struct HeldCallable
{
    virtual void Slot0();
    virtual void Invoke(int&& nValue, void* pTail);
};

struct SmallObjectHolder
{
    union
    {
        unsigned long long nStorage;        // 0x00: the object's vtable when inline, else its address | 1
        unsigned char nFlags;               // 0x00: bit 0 set when the object is on the heap
    };
    char pad08[0x48];
    char aTail[8];                          // 0x50
};

inline HeldCallable* GetHeld(SmallObjectHolder* pHolder)
{
    return (pHolder->nFlags & 1) ? (HeldCallable*)(pHolder->nStorage & ~1ull) : (HeldCallable*)pHolder;
}

// 0x00000001410C34C0
int sub_00000001410C34C0(SmallObjectHolder* pHolder)
{
    if (GetHeld(pHolder))
        GetHeld(pHolder)->Invoke(0, pHolder->aTail);
    return 0;
}
