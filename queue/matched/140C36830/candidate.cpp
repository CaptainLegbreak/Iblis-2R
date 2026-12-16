struct Object_140C36830
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;              // bit 0 set: a heap pointer, clear: the object lives in the slot
};

void sub_000000014005F1C0(Tagged14005F1C0* pSlot);   // 0x000000014005F1C0

static inline Object_140C36830* Get_140C36830(Tagged14005F1C0* pSlot)
{
    if (*(unsigned char*)pSlot & 1)
        return (Object_140C36830*)(pSlot->nValue & ~1ull);
    return (Object_140C36830*)pSlot;
}

struct Holder_140C36830
{
    Tagged14005F1C0 tFirst;                  // 0x00
    char pad08[0x28];
    Tagged14005F1C0 tSecond;                 // 0x30
    char pad38[0x20];
    Tagged14005F1C0 tThird;                  // 0x58
};

// Destroys the objects in the three tagged slots (last first) and releases each slot.
// 0x0000000140C36830
void sub_0000000140C36830(Holder_140C36830* pThis)
{
    Object_140C36830* pObject = Get_140C36830(&pThis->tThird);
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(&pThis->tThird);
    }
    pObject = Get_140C36830(&pThis->tSecond);
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(&pThis->tSecond);
    }
    pObject = Get_140C36830(&pThis->tFirst);
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(&pThis->tFirst);
    }
}
