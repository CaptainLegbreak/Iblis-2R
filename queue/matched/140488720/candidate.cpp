// Swaps two small-buffer slots holding polymorphic objects (inline, or on the heap when the low bit is set) through
// a temporary slot: move-assign is reset (destroy, free the heap block, mark empty) then move (0x14007E690).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
typedef void (*PFN_Free_415AEB00)(IAllocator_415AEB00* pThis, void* pMemory);
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140064930_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140064930_Object* Get()
    {
        return bHeap ? (sub_0000000140064930_Object*)(nValue & ~1ull) : (sub_0000000140064930_Object*)this;
    }
};

struct TaggedSlot14007E4D0;

unsigned long long* sub_000000014007E690(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007E690
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);              // 0x000000014007E4D0

// 0x14007E460, inlined: move-assign.
static __forceinline void MoveAssign_140488720(Tagged14005F1C0* pSlot, void* pSource)
{
    if (sub_0000000140064930_Object* pHeld = pSlot->Get())
    {
        pHeld->Destroy(0);
        if (pSlot->bHeap)
        {
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            PFN_Free_415AEB00 pfnFree = (*(PFN_Free_415AEB00**)pAllocator)[4];
            pfnFree(pAllocator, pSlot->Get());
        }
        pSlot->nValue = 1;
    }
    sub_000000014007E690((unsigned long long*)pSlot, (const unsigned long long*)pSource);
}

struct Slot_140488720
{
    Tagged14005F1C0 tTag;
    unsigned long long aRest[4];
};

// 0x0000000140488720
void sub_0000000140488720(Slot_140488720* pLeft, Slot_140488720* pRight)
{
    Slot_140488720 tTemp;
    tTemp.tTag.nValue = 1;
    sub_000000014007E690((unsigned long long*)&tTemp.tTag, (const unsigned long long*)pLeft);
    MoveAssign_140488720(&pLeft->tTag, pRight);
    MoveAssign_140488720(&pRight->tTag, &tTemp);
    sub_000000014007E4D0((TaggedSlot14007E4D0*)&tTemp);
}
