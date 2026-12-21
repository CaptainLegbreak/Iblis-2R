// Records a change in a blz::vector of 24-byte override records: an entry with the same key (c, a, b, f) whose current
// value equals the change's old value takes the new value, and is erased when that is its original value again
// (an original of 0x80 is never touched); otherwise the change is appended (push_back with blz's self-insertion
// guard and 1.5x growth, inlined).


#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct OverrideRecord_140A60560
{
    unsigned long long nA;          // 0x00
    unsigned long long nB;          // 0x08
    unsigned char nC;               // 0x10
    unsigned char nOriginal;        // 0x11
    unsigned char nValue;           // 0x12
    unsigned int nF;                // 0x14
};

inline void CopyRange(const OverrideRecord_140A60560* pFirst, const OverrideRecord_140A60560* pLast, OverrideRecord_140A60560* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

inline void MoveRange(const OverrideRecord_140A60560* pFirst, const OverrideRecord_140A60560* pLast, OverrideRecord_140A60560* pDest)
{
    memcpy(pDest, pFirst, (pLast - pFirst) * sizeof(OverrideRecord_140A60560));
}

struct Queue_140A30A60
{
    OverrideRecord_140A60560* pData;                 // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity : 63;               // 0x10
    unsigned long long bInline : 1;

    void Deallocate(OverrideRecord_140A60560* pMemory)
    {
        if (!bInline)
            sub_0000000140BB4BD0()->Free(pMemory);
    }

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
            if (nNewCapacity < nRequired)
                nNewCapacity = nRequired;
            nCapacity = nNewCapacity;
            OverrideRecord_140A60560* pNew = (OverrideRecord_140A60560*)sub_0000000140BB4BD0()->Allocate(nNewCapacity * sizeof(OverrideRecord_140A60560), 16);
            CopyRange(pData, pData + nSize, pNew);
            Deallocate(pData);
            bInline = 0;
            pData = pNew;
        }
    }

    void PushBack(const OverrideRecord_140A60560& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        OverrideRecord_140A60560* pSlot = &pData[nSize];
        if (nIndex < nSize)
            *pSlot = pData[nIndex];
        else
            *pSlot = tValue;
        ++nSize;
    }
};

namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000140A60560
__declspec(noinline) void sub_0000000140A60560(Queue_140A30A60* pVector, const OverrideRecord_140A60560* pChange)
{
    for (OverrideRecord_140A60560* pRecord = pVector->pData; pRecord != pVector->pData + pVector->nSize; ++pRecord)
    {
        if (pRecord->nC == pChange->nC && pRecord->nA == pChange->nA && pRecord->nB == pChange->nB
            && pRecord->nF == pChange->nF && pRecord->nValue == pChange->nOriginal)
        {
            if (pRecord->nOriginal == 0x80)
                return;
            pRecord->nValue = pChange->nValue;
            if (pRecord->nOriginal == pRecord->nValue)
            {
                MoveRange(pRecord + 1, pVector->pData + pVector->nSize, pRecord);
                --pVector->nSize;
            }
            return;
        }
    }
    pVector->PushBack(*pChange);
}
}

struct Owner_140A35810
{
    char unk0x00[0x38];
    Queue_140A30A60 tOverrides;             // 0x38
};

inline void RecordChange_140A35810(Queue_140A30A60* pVector, OverrideRecord_140A60560 tChange)
{
    sub_0000000140A60560(pVector, &tChange);
}

// Records an override of kind 0x0B for the two given keys, with original 0x80, value 0x80 and no index.
// 0x0000000140A35810
void sub_0000000140A35810(Owner_140A35810* pThis, unsigned long long nA, unsigned long long nB)
{
    const OverrideRecord_140A60560 tChange = { nA, nB, 0x0B, 0x80, 0x80, 0xFFFFFFFF };
    RecordChange_140A35810(&pThis->tOverrides, tChange);
}
