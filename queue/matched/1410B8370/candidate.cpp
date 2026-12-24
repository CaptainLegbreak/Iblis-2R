// Calls slot 1 of every held object in an array of small-buffer slots (object inline, or on the heap when the low
// bit of the slot is set), passing the caller's argument.
struct Held_00000001410B8370
{
    virtual void Slot0();
    virtual void Invoke(void* pArg);
};

union Tagged_00000001410B8370
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Held_00000001410B8370* Get()
    {
        return bHeap ? (Held_00000001410B8370*)(nValue & ~1ull) : (Held_00000001410B8370*)this;
    }
};

struct Slot_00000001410B8370
{
    Tagged_00000001410B8370 tHeld;   // 0x00
    char aStorage[0x20];             // 0x08
};

struct SlotArray_00000001410B8370
{
    Slot_00000001410B8370* pData;    // 0x00
    unsigned long long nCount;       // 0x08
};

// 0x00000001410B8370
void sub_00000001410B8370(SlotArray_00000001410B8370* pArray, void* pArg)
{
    for (unsigned long long i = 0; i < pArray->nCount; ++i)
    {
        if (pArray->pData[i].tHeld.Get())
            pArray->pData[i].tHeld.Get()->Invoke(pArg);
    }
}
