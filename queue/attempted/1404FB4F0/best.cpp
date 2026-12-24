// iblis: std:c++17
#include <intrin.h>
#include <vcruntime_new.h>

using U64 = unsigned long long;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(U64 nSize, U64 nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* p);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Control
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    volatile long strong;
    volatile long weak;

    void Release()
    {
        if (_InterlockedExchangeAdd(&strong, -1) == 1)
        {
            Dispose();
            if (_InterlockedExchangeAdd(&weak, -1) == 1)
                Destroy();
        }
    }

    bool Acquire()
    {
        long n = strong;
        while (n)
        {
            long prior = _InterlockedCompareExchange(&strong, n + 1, n);
            if (prior == n)
                return true;
            n = prior;
        }
        return false;
    }
};

struct Member20_14050F630
{
    void* pValue;
    Control* pControl;

    void Release()
    {
        if (pControl && _InterlockedExchangeAdd(&pControl->strong, -1) == 1)
        {
            Control* p = pControl;
            p->Dispose();
            if (_InterlockedExchangeAdd(&p->weak, -1) == 1)
                pControl->Destroy();
        }
    }
};
Member20_14050F630* sub_00000001400869B0(Member20_14050F630* pThis, Member20_14050F630* pRight);   // 0x00000001400869B0

struct PendingObject_1404FB4F0
{
    char _unk0x00[0x128];
    unsigned char bReady;
};

struct Request_1404FB4F0
{
    int nType;
    char _unk0x04[8];
    int nMode;
    char _unk0x10[0xC8];
    U64 nKey;
};

struct Object_140528F40
{
    PendingObject_1404FB4F0* pObject;
    Control* pControl;
    Request_1404FB4F0* pRequest;
    char _unk0x18[0xD0];
    Object_140528F40(Object_140528F40&& tOther);   // 0x0000000140528F40
};
struct Element_1404D70A0;
struct Array_1404D70A0;
void sub_00000001404D99C0(Element_1404D70A0* pElement);   // 0x00000001404D99C0
void sub_00000001404D70A0(Array_1404D70A0* pArray);   // 0x00000001404D70A0

struct Vector_14052FB20
{
    Object_140528F40* pData;
    U64 nSize;
    U64 nCapacity : 63;
    U64 bFixed : 1;

    void Reserve(U64 nCount);   // 0x000000014052FB20

    void Append(Object_140528F40& tItem)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Object_140528F40(static_cast<Object_140528F40&&>(tItem));
        ++nSize;
    }
};

struct LocalRecords_1404FB4F0 : Vector_14052FB20
{
    alignas(8) char aStorage[16 * sizeof(Object_140528F40)];

    explicit LocalRecords_1404FB4F0(Vector_14052FB20& tSource)
    {
        pData = reinterpret_cast<Object_140528F40*>(aStorage);
        nCapacity = 16;
        bFixed = 1;
        if (!tSource.bFixed)
        {
            pData = tSource.pData;
            nSize = tSource.nSize;
            nCapacity = tSource.nCapacity;
            bFixed = 0;
            tSource.pData = nullptr;
            tSource.nSize = 0;
            tSource.nCapacity = 0;
        }
        else
        {
            nSize = 0;
            auto* pFirst = tSource.pData;
            auto* pLast = pFirst + tSource.nSize;
            U64 nCount = pLast - pFirst;
            if (nCount > nCapacity)
            {
                pData = static_cast<Object_140528F40*>(sub_0000000140B3AC60()->Allocate(sizeof(Object_140528F40) * nCount, 16));
                nCapacity = nCount;
                bFixed = 0;
            }
            auto* pOut = pData;
            for (; pFirst != pLast; ++pFirst, ++pOut)
                new (pOut) Object_140528F40(static_cast<Object_140528F40&&>(*pFirst));
            nSize = nCount;
        }

        auto* pEnd = tSource.pData + tSource.nSize;
        for (auto* p = tSource.pData; p != pEnd; ++p)
            sub_00000001404D99C0(reinterpret_cast<Element_1404D70A0*>(p));
        tSource.nSize = 0;
    }
};

struct Entry
{
    PendingObject_1404FB4F0* object;
    Control* control;
    U64 nValue;
    U64 nExtra;
    unsigned int nKey;
    unsigned int nFlags;
};

struct Array
{
    Entry* data;
    U64 count;
    U64 capacity : 63;
    U64 fixed : 1;
};

struct LocalEntries_1404FB4F0 : Array
{
    alignas(8) char storage[32 * sizeof(Entry)];
};

struct Block_57E710 { U64 values[8]; };
struct Queue_57E710
{
    Block_57E710** map;
    U64 mapSize;
    U64 offset;
    U64 size;

    bool Contains(U64 nKey) const
    {
        U64 nEnd = offset + size;
        for (U64 j = offset; j != nEnd; ++j)
            if (map[(j >> 3) & (mapSize - 1)]->values[j & 7] == nKey)
                return true;
        return false;
    }
};
U64* sub_000000014050FD00(Queue_57E710* self);   // 0x000000014050FD00

struct Owner_1404FB4F0
{
    char _unk0x00[0xA0];
    Vector_14052FB20 tRecords[1];
    char _unk0xB8[0xE80];
    char aRequests[0x20];
    char aEntries[0x78];
    Queue_57E710 tKeys;
    char _unk0xFF0[0x50];
    Array tPending;
};

struct Result_1404FB4F0
{
    Request_1404FB4F0* pRequest;
    Member20_14050F630 tMember;
};

Member20_14050F630* sub_00000001404E6C40(Owner_1404FB4F0* pThis, Member20_14050F630* pOut, Object_140528F40* pItem, bool bReady);   // 0x00000001404E6C40
Result_1404FB4F0* sub_000000014050D9D0(void* pMap, U64* pKey);   // 0x000000014050D9D0
void sub_00000001404F9F80(Owner_1404FB4F0* pThis, Request_1404FB4F0* pRequest, Member20_14050F630* pResult);   // 0x00000001404F9F80
void sub_000000014050CA60(Array* pOut, Array* pSource);   // 0x000000014050CA60
void sub_0000000140522E30(Array* pArray, Entry* pItem, U64* pValue, unsigned int* pKey, U64* pExtra, unsigned int* pFlags);   // 0x0000000140522E30
Member20_14050F630* sub_00000001404EEB90(Owner_1404FB4F0* pThis, Member20_14050F630* pOut, Entry* pItem);   // 0x00000001404EEB90
Member20_14050F630* sub_000000014050D740(void* pMap, unsigned int* pKey);   // 0x000000014050D740
void sub_00000001404D6CB0(Array* self);   // 0x00000001404D6CB0

// Process both pending lists from snapshots so requests can be requeued during traversal.
// 0x00000001404FB4F0
void sub_00000001404FB4F0(Owner_1404FB4F0* pThis)
{
    alignas(16) LocalRecords_1404FB4F0 tRecords(pThis->tRecords[0]);
    auto* pLast = tRecords.pData + tRecords.nSize;
    for (auto* p = tRecords.pData; p != pLast; ++p)
    {
        const unsigned char bReady = p->pObject->bReady;
        if (!bReady)
        {
            pThis->tRecords[0].Append(*p);
            continue;
        }

        Member20_14050F630 tResult;
        sub_00000001404E6C40(pThis, &tResult, p, true);
        if (p->pRequest)
        {
            Result_1404FB4F0 tCopy = {p->pRequest, {tResult.pValue, tResult.pControl}};
            if (tCopy.tMember.pControl && !tCopy.tMember.pControl->Acquire())
                tCopy.tMember.pValue = nullptr;
            auto* pSlot = sub_000000014050D9D0(pThis->aRequests, &p->pRequest->nKey);
            pSlot->pRequest = tCopy.pRequest;
            sub_00000001400869B0(&pSlot->tMember, &tCopy.tMember);
            tCopy.tMember.Release();

            auto* pRequest = p->pRequest;
            U64 nKey = pRequest->nKey;
            if (pRequest->nType == 1 && pRequest->nMode != 12 && !pThis->tKeys.Contains(nKey))
                *sub_000000014050FD00(&pThis->tKeys) = nKey;
            sub_00000001404F9F80(pThis, p->pRequest, &tResult);
        }
        if (tResult.pControl)
            tResult.pControl->Release();
    }
    sub_00000001404D70A0(reinterpret_cast<Array_1404D70A0*>(&tRecords));

    alignas(16) LocalEntries_1404FB4F0 tEntries;
    tEntries.data = reinterpret_cast<Entry*>(tEntries.storage);
    tEntries.count = 0;
    tEntries.capacity = 32;
    tEntries.fixed = 1;
    sub_000000014050CA60(&tEntries, &pThis->tPending);
    auto* pEnd = tEntries.data + tEntries.count;
    for (auto* p = tEntries.data; p != pEnd; ++p)
    {
        if (!p->object->bReady)
        {
            sub_0000000140522E30(&pThis->tPending, p, &p->nValue, &p->nKey, &p->nExtra, &p->nFlags);
            continue;
        }
        Member20_14050F630 tResult;
        sub_00000001404EEB90(pThis, &tResult, p);
        void* pValue = tResult.pValue;
        if (pValue)
        {
            auto* pTarget = sub_000000014050D740(pThis->aEntries, &p->nKey);
            if (tResult.pControl && !tResult.pControl->Acquire())
                pValue = nullptr;
            pTarget->pValue = pValue;
            auto* pOld = pTarget->pControl;
            pTarget->pControl = tResult.pControl;
            if (pOld)
                pOld->Release();
        }
        tResult.Release();
    }
    sub_00000001404D6CB0(&tEntries);
}
