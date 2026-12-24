// 0x000000014007E460  lane 2r-djd1
// Resets a small-buffer slot holding a polymorphic object (inline, or on the heap when the low bit is set):
// destroys the held object, frees its heap block, marks the slot empty, then hands the slot to 0x14007E690.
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

unsigned long long* sub_000000014007E690(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007E690

// 0x000000014007E460
void sub_000000014007E460(Tagged14005F1C0* pSlot, void* pSource)
{
    if (sub_0000000140064930_Object* pHeld = pSlot->Get())
    {
        pHeld->Destroy(0);
        if (pSlot->bHeap)
        {
            // The allocator's Free slot is read before the pointer is unwrapped.
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            PFN_Free_415AEB00 pfnFree = (*(PFN_Free_415AEB00**)pAllocator)[4];
            pfnFree(pAllocator, pSlot->Get());
        }
        pSlot->nValue = 1;
    }
    sub_000000014007E690((unsigned long long*)pSlot, (const unsigned long long*)pSource);
}
