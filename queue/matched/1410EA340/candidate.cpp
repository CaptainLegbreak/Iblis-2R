// Destroys the two tagged slots of the pair, the one at 0x28 first: with bit 0 set a slot holds a heap pointer (tag
// cleared), otherwise the object lives in the slot itself. The slot at 0 goes through the inlined sub_0000000140069E80;
// the one at 0x28 tests the object for null after choosing it (test rcx after the merge), so it is written out.
struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Pair_00000001410EA340
{
    sub_0000000140069E80_Slot tFirst;       // 0x00
    unsigned char aUnknown08[0x20];
    sub_0000000140069E80_Slot tSecond;      // 0x28
};

// The inlined sub_0000000140069E80.
inline void DestroySlot_00000001410EA340(sub_0000000140069E80_Slot* pSlot)
{
    sub_0000000140069E80_Object* pObject;
    if (*(unsigned char*)pSlot & 1)
    {
        pObject = (sub_0000000140069E80_Object*)(pSlot->nTagged & ~1ull);
        if (!pObject)
        {
            return;
        }
    }
    else
    {
        pObject = (sub_0000000140069E80_Object*)pSlot;
    }
    pObject->Destroy(0);
    sub_000000014005F1C0((Tagged14005F1C0*)pSlot);
}

// 0x00000001410EA340
void sub_00000001410EA340(Pair_00000001410EA340* pThis)
{
    sub_0000000140069E80_Object* pSecond;
    if (*(unsigned char*)&pThis->tSecond & 1)
        pSecond = (sub_0000000140069E80_Object*)(pThis->tSecond.nTagged & ~1ull);
    else
        pSecond = (sub_0000000140069E80_Object*)&pThis->tSecond;
    if (pSecond)
    {
        pSecond->Destroy(0);
        sub_000000014005F1C0((Tagged14005F1C0*)&pThis->tSecond);
    }
    DestroySlot_00000001410EA340(&pThis->tFirst);
}
