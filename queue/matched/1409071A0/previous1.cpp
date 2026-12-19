// Clears a vector of 0x18-byte entries, dropping each entry's counted reference (the last one is released through
// slot 3).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Counted_1409071A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int unk0x08;
    long volatile nRefs;   // 0x0C
};
struct Entry_1409071A0
{
    void* unk0x00;
    Counted_1409071A0* pRef;   // 0x08
    void* unk0x10;
};
struct Object_1409071A0
{
    char unk0x00[0x38];
    Entry_1409071A0* pBegin;   // 0x38
    Entry_1409071A0* pEnd;   // 0x40
};

// 0x00000001409071A0
void sub_00000001409071A0(Object_1409071A0* pThis)
{
    Entry_1409071A0* pEnd = pThis->pEnd;
    for (Entry_1409071A0* pEntry = pThis->pBegin; pEntry != pEnd; ++pEntry)
    {
        Counted_1409071A0* pRef = pEntry->pRef;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        {
            pRef->Release();
        }
    }
    pThis->pEnd = pThis->pBegin;
}
