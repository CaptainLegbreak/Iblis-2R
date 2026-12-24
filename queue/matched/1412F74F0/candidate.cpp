struct sub_0000000140064930_Slot;
void sub_000000014005EF70(sub_0000000140064930_Slot* pSlot);   // 0x000000014005EF70
struct IAllocator1412F74F0 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IDestroyable1413861A0 { virtual void Destroy(int bFree); };
struct D2Object1412F74F0Strc
{
    char pUnused00[0x10];
    IAllocator1412F74F0* pAllocator;
    char pUnused18[0x28];
    unsigned long long nTaggedTarget;
    char pUnused48[0x30];
    void* pBuffer;
    char pUnused80[0x10];
    void* pBufferEnd;
};

// Destroys the tagged target at +0x40, frees the buffer through the object's allocator and clears it.
// 0x00000001412F74F0
int sub_00000001412F74F0(D2Object1412F74F0Strc* pObject)
{
    IDestroyable1413861A0* pTarget = (*(const unsigned char*)&pObject->nTaggedTarget & 1)
        ? (IDestroyable1413861A0*)(pObject->nTaggedTarget & ~1ull)
        : (IDestroyable1413861A0*)&pObject->nTaggedTarget;
    if (pTarget)
    {
        pTarget->Destroy(0);
        sub_000000014005EF70((sub_0000000140064930_Slot*)&pObject->nTaggedTarget);
    }
    pObject->pAllocator->Free(pObject->pBuffer);
    pObject->pBuffer = 0;
    pObject->pBufferEnd = 0;
    return 0;
}
