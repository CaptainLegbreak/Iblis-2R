struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct sub_0000000140069E80_Slot;
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
struct IDestroyable141114250 { virtual void Destroy(int bFree); };
struct D2Object141114250Strc
{
    unsigned long long nTaggedTarget;
    char pUnused08[0x20];
    void* pData;
    long long nSize;
    long long nCapacity;
};

// Frees the owned buffer, destroys the target (inline when bit 0 is clear, a heap pointer otherwise), then
// clears the slot.
// 0x0000000141114250
void sub_0000000141114250(D2Object141114250Strc* pObject)
{
    if (pObject->nCapacity >= 0)
    {
        void* pData = pObject->pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    IDestroyable141114250* pTarget;
    if (!(*(const unsigned char*)pObject & 1))
    {
        pTarget = (IDestroyable141114250*)pObject;
    }
    else
    {
        pTarget = (IDestroyable141114250*)(pObject->nTaggedTarget & ~1ull);
        if (!pTarget)
        {
            return;
        }
    }
    pTarget->Destroy(0);
    sub_000000014005F1C0((sub_0000000140069E80_Slot*)pObject);
}
