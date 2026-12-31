#include <intrin.h>
extern "C" void* memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memcpy, _InterlockedOr64)

struct Allocator_1409ABE20
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Recipient_1409ABE20
{
    char pad00[0x28];
    long long aSeen[1];                     // 0x28: a bit for each queue
};
struct Queue_1409ABE20
{
    unsigned int nId;                       // 0x00
    char pad04[4];
    Recipient_1409ABE20** ppData;           // 0x08
    int nCapacity;                          // 0x10
    int nCount;                             // 0x14
    char pad18;
    bool bError;                            // 0x19
    char pad1A[0xE];
    Allocator_1409ABE20* pAllocator;        // 0x28

    // Makes room for half as many again, or for 4096 at first.
    __forceinline void Grow()
    {
        if (nCapacity == 0)
            nCapacity = 4096;
        else
            nCapacity = (int)((float)nCapacity * 0.5f + (float)nCapacity);
        Recipient_1409ABE20** const ppNew = (Recipient_1409ABE20**)pAllocator->Allocate((long long)nCapacity * 8, 8);
        if (ppData && ppNew)
        {
            memcpy(ppNew, ppData, (long long)nCount * 8);
            pAllocator->Free(ppData);
        }
        ppData = ppNew;
    }
};

// Marks the recipient once for this queue id, then appends it, growing the pointer array as needed.
// 0x00000001409ABE20
bool sub_00000001409ABE20(Queue_1409ABE20* pThis, Recipient_1409ABE20* pRecipient)
{
    const unsigned long long nId = pThis->nId;
    const unsigned long long nWord = nId >> 6;
    const unsigned long long nMask = 1ull << ((unsigned int)nId & 63);
    if (!(pRecipient->aSeen[nWord] & nMask))
    {
        _InterlockedOr64(&pRecipient->aSeen[nWord], (long long)nMask);
        Recipient_1409ABE20** ppData = pThis->ppData;
        if (!ppData || pThis->nCount >= pThis->nCapacity)
        {
            pThis->Grow();
            ppData = pThis->ppData;
            if (ppData <= 0)
            {
                pThis->bError = true;
                return false;
            }
        }
        ppData[pThis->nCount++] = pRecipient;
        return true;
    }
    return false;
}
