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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

struct Member20_14057E040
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
Member20_14057E040* sub_0000000140097000(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000

struct PendingObject_140569F00
{
    char _unk0x00[0x128];
    unsigned char bReady;
};

struct Request_140569F00
{
    int nType;
    char _unk0x04[8];
    int nMode;
    char _unk0x10[0xC8];
    U64 nKey;
};

struct Object_140597870
{
    PendingObject_140569F00* pObject;
    Control* pControl;
    Request_140569F00* pRequest;
    char _unk0x18[0xD0];
    Object_140597870(Object_140597870&& tOther);   // 0x0000000140597870
};
struct Element_1405458F0;
struct Array_1405458F0;
void sub_0000000140548210(Element_1405458F0* pElement);   // 0x0000000140548210
void sub_00000001405458F0(Array_1405458F0* pArray);   // 0x00000001405458F0

struct Vector_14059E450
{
    Object_140597870* pData;
    U64 nSize;
    U64 nCapacity : 63;
    U64 bFixed : 1;

    void Reserve(U64 nCount);   // 0x000000014059E450

    void Append(Object_140597870& tItem)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        new (pData + nSize) Object_140597870(static_cast<Object_140597870&&>(tItem));
        ++nSize;
    }
};

struct LocalRecords_140569F00 : Vector_14059E450
{
    alignas(8) char aStorage[16 * sizeof(Object_140597870)];

    explicit LocalRecords_140569F00(Vector_14059E450& tSource)
    {
        pData = reinterpret_cast<Object_140597870*>(aStorage);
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
                pData = static_cast<Object_140597870*>(sub_0000000140BB4BD0()->Allocate(sizeof(Object_140597870) * nCount, 16));
                nCapacity = nCount;
                bFixed = 0;
            }
            auto* pOut = pData;
            for (; pFirst != pLast; ++pFirst, ++pOut)
                new (pOut) Object_140597870(static_cast<Object_140597870&&>(*pFirst));
            nSize = nCount;
        }

        auto* pEnd = tSource.pData + tSource.nSize;
        for (auto* p = tSource.pData; p != pEnd; ++p)
            sub_0000000140548210(reinterpret_cast<Element_1405458F0*>(p));
        tSource.nSize = 0;
    }
};

struct Entry
{
    PendingObject_140569F00* object;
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

struct LocalEntries_140569F00 : Array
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
U64* sub_000000014057E710(Queue_57E710* self);   // 0x000000014057E710

struct Owner_140569F00
{
    char _unk0x00[0xA0];
    Vector_14059E450 tRecords[1];
    char _unk0xB8[0xE80];
    char aRequests[0x20];
    char aEntries[0x78];
    Queue_57E710 tKeys;
    char _unk0xFF0[0x50];
    Array tPending;
};

struct Result_140569F00
{
    Request_140569F00* pRequest;
    Member20_14057E040 tMember;
};

Member20_14057E040* sub_00000001405554F0(Owner_140569F00* pThis, Member20_14057E040* pOut, Object_140597870* pItem, bool bReady);   // 0x00000001405554F0
Result_140569F00* sub_000000014057C3E0(void* pMap, U64* pKey);   // 0x000000014057C3E0
void sub_0000000140568990(Owner_140569F00* pThis, Request_140569F00* pRequest, Member20_14057E040* pResult);   // 0x0000000140568990
void sub_000000014057B470(Array* pOut, Array* pSource);   // 0x000000014057B470
void sub_00000001405917C0(Array* pArray, Entry* pItem, U64* pValue, unsigned int* pKey, U64* pExtra, unsigned int* pFlags);   // 0x00000001405917C0
Member20_14057E040* sub_000000014055D4E0(Owner_140569F00* pThis, Member20_14057E040* pOut, Entry* pItem);   // 0x000000014055D4E0
Member20_14057E040* sub_000000014057C150(void* pMap, unsigned int* pKey);   // 0x000000014057C150
void sub_0000000140545500(Array* self);   // 0x0000000140545500

// Process both pending lists from snapshots so requests can be requeued during traversal.
// 0x0000000140569F00
void sub_0000000140569F00(Owner_140569F00* pThis)
{
    alignas(16) LocalRecords_140569F00 tRecords(pThis->tRecords[0]);
    auto* pLast = tRecords.pData + tRecords.nSize;
    for (auto* p = tRecords.pData; p != pLast; ++p)
    {
        const unsigned char bReady = p->pObject->bReady;
        if (!bReady)
        {
            pThis->tRecords[0].Append(*p);
            continue;
        }

        Member20_14057E040 tResult;
        sub_00000001405554F0(pThis, &tResult, p, true);
        if (p->pRequest)
        {
            Result_140569F00 tCopy = {p->pRequest, {tResult.pValue, tResult.pControl}};
            if (tCopy.tMember.pControl && !tCopy.tMember.pControl->Acquire())
                tCopy.tMember.pValue = nullptr;
            auto* pSlot = sub_000000014057C3E0(pThis->aRequests, &p->pRequest->nKey);
            pSlot->pRequest = tCopy.pRequest;
            sub_0000000140097000(&pSlot->tMember, &tCopy.tMember);
            tCopy.tMember.Release();

            auto* pRequest = p->pRequest;
            U64 nKey = pRequest->nKey;
            if (pRequest->nType == 1 && pRequest->nMode != 12 && !pThis->tKeys.Contains(nKey))
                *sub_000000014057E710(&pThis->tKeys) = nKey;
            sub_0000000140568990(pThis, p->pRequest, &tResult);
        }
        if (tResult.pControl)
            tResult.pControl->Release();
    }
    sub_00000001405458F0(reinterpret_cast<Array_1405458F0*>(&tRecords));

    alignas(16) LocalEntries_140569F00 tEntries;
    tEntries.data = reinterpret_cast<Entry*>(tEntries.storage);
    tEntries.count = 0;
    tEntries.capacity = 32;
    tEntries.fixed = 1;
    sub_000000014057B470(&tEntries, &pThis->tPending);
    auto* pEnd = tEntries.data + tEntries.count;
    for (auto* p = tEntries.data; p != pEnd; ++p)
    {
        if (!p->object->bReady)
        {
            sub_00000001405917C0(&pThis->tPending, p, &p->nValue, &p->nKey, &p->nExtra, &p->nFlags);
            continue;
        }
        Member20_14057E040 tResult;
        sub_000000014055D4E0(pThis, &tResult, p);
        void* pValue = tResult.pValue;
        if (pValue)
        {
            auto* pTarget = sub_000000014057C150(pThis->aEntries, &p->nKey);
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
    sub_0000000140545500(&tEntries);
}
