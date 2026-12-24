#include <memory>

extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Payload_14054F460
{
    char aData[0x318];

    Payload_14054F460(const Payload_14054F460& t);   // 0x00000001405628A0
};

struct RefCounts_140562480
{
    void* pVtbl;                            // 0x00
    long nStrong;                           // 0x08
    long nWeak;                             // 0x0C
};

struct WeakRef_140562480
{
    void* pObject;                          // 0x00
    RefCounts_140562480* pCounts;           // 0x08

    WeakRef_140562480(const WeakRef_140562480& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        if (pCounts)
            _InterlockedExchangeAdd(&pCounts->nWeak, 1);
    }
};

struct Record
{
    Payload_14054F460 tPayload;             // 0x000
    WeakRef_140562480 tRef;                 // 0x318
};
void sub_0000000140528910(Record* pFirst, Record* pLast);   // 0x0000000140528910

// Copies the range [pFirst, pLast) of records to raw storage at pDest.
// 0x0000000140562480
void sub_0000000140562480(void*, const Record* pFirst, const Record* pLast, Record* pDest)
{
    pDest = std::uninitialized_copy(pFirst, pLast, pDest);
    sub_0000000140528910(pDest, pDest);
}
