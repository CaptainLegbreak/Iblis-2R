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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Entry_140168EC0
{
    int nId;                                // 0x00
    int nResult;                            // 0x04
    int nExtra;                             // 0x08
    bool bFlag;                             // 0x0C

    Entry_140168EC0(int nId_, int nResult_, int nExtra_, bool bFlag_) : nId(nId_), nResult(nResult_), nExtra(nExtra_), bFlag(bFlag_) {}
};

struct Vector_140168EC0
{
    Entry_140168EC0* pData;                         // 0x00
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
            Entry_140168EC0* pNew = (Entry_140168EC0*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_140168EC0), 0x10);
            Entry_140168EC0* pOut = pNew;
            Entry_140168EC0* pEnd = pData + nSize;
            for (Entry_140168EC0* p = pData; p != pEnd; ++p, ++pOut)
                new (pOut) Entry_140168EC0(static_cast<Entry_140168EC0&&>(*p));
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Entry_140168EC0& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        if (nIndex < nSize)
            new (pData + nSize) Entry_140168EC0(pData[nIndex]);
        else
            new (pData + nSize) Entry_140168EC0(tValue);
        ++nSize;
    }
};

struct Source_140168EC0
{
    unsigned long long n00;                 // 0x00
    int nId;                                // 0x08
};
struct Collector_140168EC0
{
    void* pContext;                         // 0x00
    int nGroup;                             // 0x08
    Vector_140168EC0* pEntries;                     // 0x10
};
int sub_00000001400F5790(int nId);   // 0x00000001400F5790
int sub_00000001401682F0(void* pContext, int nGroup, int nId, bool* pbFlag, int* pnExtra);   // 0x00000001401682F0

// Adds the entry of an object to a collector when the object belongs to the collector's group.
// 0x0000000140168EC0
void sub_0000000140168EC0(void* pUnused, Source_140168EC0* pSource, void* pUser)
{
    Collector_140168EC0* pCollector = (Collector_140168EC0*)pUser;
    if (!pSource || !pCollector)
        return;
    int nId = pSource->nId;
    int nGroup = sub_00000001400F5790(nId);
    if (nGroup != pCollector->nGroup)
        return;
    bool bFlag = false;
    int nExtra = 0;
    int nResult = sub_00000001401682F0(pCollector->pContext, pCollector->nGroup, nId, &bFlag, &nExtra);
    if (nResult < 0)
        return;
    Entry_140168EC0 tEntry(nId, nResult, nExtra, bFlag);
    pCollector->pEntries->PushBack(tEntry);
}
