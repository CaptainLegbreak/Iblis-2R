// Clears a vector of 0x18-byte entries, dropping each entry's counted reference (the last one is released through
// slot 3).

#include <intrin.h>

struct Counted_140895B80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int unk0x08;
    long volatile nRefs;   // 0x0C
};
struct Entry_140895B80
{
    void* unk0x00;
    Counted_140895B80* pRef;   // 0x08
    void* unk0x10;
};
struct Object_140895B80
{
    char unk0x00[0x38];
    Entry_140895B80* pBegin;   // 0x38
    Entry_140895B80* pEnd;   // 0x40
};

// 0x0000000140895B80
void sub_0000000140895B80(Object_140895B80* pThis)
{
    Entry_140895B80* pEnd = pThis->pEnd;
    for (Entry_140895B80* pEntry = pThis->pBegin; pEntry != pEnd; ++pEntry)
    {
        Counted_140895B80* pRef = pEntry->pRef;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        {
            pRef->Release();
        }
    }
    pThis->pEnd = pThis->pBegin;
}
