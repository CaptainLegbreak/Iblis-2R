struct sub_0000000140069E80_Slot;
void sub_000000014005F1C0(sub_0000000140069E80_Slot* pSlot);   // 0x000000014005F1C0
struct IAllocator1413861A0 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IDestroyable1413861A0 { virtual void Destroy(int bFree); };
struct D2Object1413861A0Strc
{
    char pUnused00[0x10];
    IAllocator1413861A0* pAllocator;
    char pUnused18[0x28];
    unsigned long long nTaggedTarget;
    char pUnused48[0x30];
    void* pBuffer;
    char pUnused80[0x10];
    void* pBufferEnd;
};

// Destroys the tagged target at +0x40, frees the buffer through the object's allocator and clears it.
// 0x00000001413861A0
int sub_00000001413861A0(D2Object1413861A0Strc* pObject)
{
    IDestroyable1413861A0* pTarget = (*(const unsigned char*)&pObject->nTaggedTarget & 1)
        ? (IDestroyable1413861A0*)(pObject->nTaggedTarget & ~1ull)
        : (IDestroyable1413861A0*)&pObject->nTaggedTarget;
    if (pTarget)
    {
        pTarget->Destroy(0);
        sub_000000014005F1C0((sub_0000000140069E80_Slot*)&pObject->nTaggedTarget);
    }
    pObject->pAllocator->Free(pObject->pBuffer);
    pObject->pBuffer = 0;
    pObject->pBufferEnd = 0;
    return 0;
}
