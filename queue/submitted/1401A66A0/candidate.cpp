// iblis: std:c++17
#include <atomic>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Entry_1401A66A0
{
    int nId;                                // 0x00
    int nResult;                            // 0x04
    int nExtra;                             // 0x08
    bool bFlag;                             // 0x0C

    Entry_1401A66A0(int nId_, int nResult_, int nExtra_, bool bFlag_) : nId(nId_), nResult(nResult_), nExtra(nExtra_), bFlag(bFlag_) {}
};

struct Vector_1401A66A0
{
    Entry_1401A66A0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_1401A66A0* pNew = (Entry_1401A66A0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1401A66A0), 0x10);
            Entry_1401A66A0* pOut = pNew;
            Entry_1401A66A0* pEnd = pData + nSize;
            for (Entry_1401A66A0* p = pData; p != pEnd; ++p, ++pOut)
                new (pOut) Entry_1401A66A0(static_cast<Entry_1401A66A0&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_1401A66A0& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        if (nIndex < nSize)
            new (pData + nSize) Entry_1401A66A0(pData[nIndex]);
        else
            new (pData + nSize) Entry_1401A66A0(tValue);
        ++nSize;
    }
};

struct Source_1401A66A0
{
    unsigned long long n00;                 // 0x00
    int nId;                                // 0x08
};
struct Collector_1401A66A0
{
    void* pContext;                         // 0x00
    int nGroup;                             // 0x08
    Vector_1401A66A0* pEntries;                     // 0x10
};
int sub_0000000140116D50(int nId);   // 0x0000000140116D50
int sub_00000001401A5AB0(void* pContext, int nGroup, int nId, bool* pbFlag, int* pnExtra);   // 0x00000001401A5AB0

// Adds the entry of an object to a collector when the object belongs to the collector's group.
// 0x00000001401A66A0
void sub_00000001401A66A0(void* pUnused, Source_1401A66A0* pSource, void* pUser)
{
    Collector_1401A66A0* pCollector = (Collector_1401A66A0*)pUser;
    if (!pSource || !pCollector)
        return;
    int nId = pSource->nId;
    int nGroup = sub_0000000140116D50(nId);
    if (nGroup != pCollector->nGroup)
        return;
    bool bFlag = false;
    int nExtra = 0;
    int nResult = sub_00000001401A5AB0(pCollector->pContext, pCollector->nGroup, nId, &bFlag, &nExtra);
    if (nResult < 0)
        return;
    Entry_1401A66A0 tEntry(nId, nResult, nExtra, bFlag);
    pCollector->pEntries->PushBack(tEntry);
}
