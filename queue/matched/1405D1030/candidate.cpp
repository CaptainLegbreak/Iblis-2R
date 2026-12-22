#include <memory>

extern "C" long _InterlockedExchangeAdd(long volatile*, long);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Payload_1405BDF30
{
    char aData[0x318];

    Payload_1405BDF30(const Payload_1405BDF30& t);   // 0x00000001405D1450
};

struct RefCounts_1405D1030
{
    void* pVtbl;                            // 0x00
    long nStrong;                           // 0x08
    long nWeak;                             // 0x0C
};

struct WeakRef_1405D1030
{
    void* pObject;                          // 0x00
    RefCounts_1405D1030* pCounts;           // 0x08

    WeakRef_1405D1030(const WeakRef_1405D1030& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        if (pCounts)
            _InterlockedExchangeAdd(&pCounts->nWeak, 1);
    }
};

struct Record
{
    Payload_1405BDF30 tPayload;             // 0x000
    WeakRef_1405D1030 tRef;                 // 0x318
};
void sub_0000000140597240(Record* pFirst, Record* pLast);   // 0x0000000140597240

// Copies the range [pFirst, pLast) of records to raw storage at pDest.
// 0x00000001405D1030
void sub_00000001405D1030(void*, const Record* pFirst, const Record* pLast, Record* pDest)
{
    pDest = std::uninitialized_copy(pFirst, pLast, pDest);
    sub_0000000140597240(pDest, pDest);
}
