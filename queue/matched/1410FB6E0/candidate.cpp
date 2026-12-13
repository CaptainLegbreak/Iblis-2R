// Calls the held callable (inline in the holder, or on the heap when the low bit of the first word is set) with a
// copy of the value.

struct HeldCallable
{
    virtual void Slot0();
    virtual void Invoke(int&& nValue);
};

union SmallObjectHolder
{
    unsigned long long nStorage;    // 0x00: the object's vtable when inline, else its address | 1
    unsigned char nFlags;           // 0x00: bit 0 set when the object is on the heap
};

inline HeldCallable* GetHeld(SmallObjectHolder* pHolder)
{
    return (pHolder->nFlags & 1) ? (HeldCallable*)(pHolder->nStorage & ~1ull) : (HeldCallable*)pHolder;
}

// The value is passed on as a fresh temporary (the callable takes it by rvalue reference).
inline int DecayCopy(const int& nValue)
{
    return nValue;
}

// 0x00000001410FB6E0
void sub_00000001410FB6E0(void* pUnused1, const int* pValue, void* pUnused3, void* pUnused4, SmallObjectHolder* pHolder)
{
    if (GetHeld(pHolder))
    {
        GetHeld(pHolder)->Invoke(DecayCopy(*pValue));
    }
}
