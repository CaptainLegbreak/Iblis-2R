// Calls slot 1 of every held object in an array of small-buffer slots (object inline, or on the heap when the low
// bit of the slot is set), passing the caller's argument.
struct Held_000000014113C9B0
{
    virtual void Slot0();
    virtual void Invoke(void* pArg);
};

union Tagged_000000014113C9B0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Held_000000014113C9B0* Get()
    {
        return bHeap ? (Held_000000014113C9B0*)(nValue & ~1ull) : (Held_000000014113C9B0*)this;
    }
};

struct Slot_000000014113C9B0
{
    Tagged_000000014113C9B0 tHeld;   // 0x00
    char aStorage[0x20];             // 0x08
};

struct SlotArray_000000014113C9B0
{
    Slot_000000014113C9B0* pData;    // 0x00
    unsigned long long nCount;       // 0x08
};

// 0x000000014113C9B0
void sub_000000014113C9B0(SlotArray_000000014113C9B0* pArray, void* pArg)
{
    for (unsigned long long i = 0; i < pArray->nCount; ++i)
    {
        if (pArray->pData[i].tHeld.Get())
            pArray->pData[i].tHeld.Get()->Invoke(pArg);
    }
}
