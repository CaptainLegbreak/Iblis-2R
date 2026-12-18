// 0x00000001413AFBE0  D2BackendServices\src\ClientTerrorZoneService.cpp
// D2R-only (Terror Zones). Builds the zone tree for a list of level ids in a small vector (55 nodes inline): a
// level whose parent (levels.txt +0x08) is a valid level goes under its parent's node (0x1413AEBB0 finds or adds
// it), any other one becomes a root. Each root is then walked by 0x1413B1100 into the output, which is cleared
// first, and the tree is freed.
#include "D2Assert.h"

using Size = unsigned long long;

struct D2LevelsTxt
{
    char _unk0x00[0x8];
    int nParentLevel;                                  // +0x08
};

struct D2DataTablesStrc
{
    unsigned char pad0x0000[0x1488];
    unsigned long long nLevelCount;                    // +0x1488
};

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct TerrorZoneNode;

struct TerrorZoneNodeVector
{
    TerrorZoneNode* pData;                             // +0x00
    Size nSize;                                        // +0x08
    Size nCapacity;                                    // +0x10, top bit: the buffer is not owned

    TerrorZoneNodeVector() : pData(nullptr), nSize(0), nCapacity(0)
    {
    }

    Size capacity() const
    {
        return nCapacity & 0x7FFFFFFFFFFFFFFF;
    }

    TerrorZoneNode& emplace_back();
    void push_back(const TerrorZoneNode& tNode);
};

void sub_00000001413B3300(TerrorZoneNodeVector* pVector, Size n);   // 0x00000001413B3300
void sub_00000001413AE8D0(TerrorZoneNodeVector* pVector);   // 0x00000001413AE8D0

struct TerrorZoneNode
{
    unsigned char nType = 0xFF;                        // +0x00
    int nId;                                           // +0x04
    TerrorZoneNodeVector tChildren;                    // +0x08
};

void sub_00000001413AE800(TerrorZoneNode* pNode, const TerrorZoneNode* pOther);   // 0x00000001413AE800

inline TerrorZoneNode& TerrorZoneNodeVector::emplace_back()
{
    if (nSize == capacity())
    {
        sub_00000001413B3300(this, capacity() + 1);
    }

    TerrorZoneNode* pSlot = new (pData + nSize) TerrorZoneNode();
    ++nSize;
    return *pSlot;
}

inline void TerrorZoneNodeVector::push_back(const TerrorZoneNode& tNode)
{
    if (nSize == capacity())
    {
        sub_00000001413B3300(this, capacity() + 1);
    }

    sub_00000001413AE800(pData + nSize, &tNode);
    ++nSize;
}

struct alignas(16) TerrorZoneSmallNodeVector : TerrorZoneNodeVector
{
    alignas(8) unsigned char aBuffer[55 * sizeof(TerrorZoneNode)];

    TerrorZoneSmallNodeVector()
    {
        pData = reinterpret_cast<TerrorZoneNode*>(aBuffer);
        nCapacity = 0x8000000000000000 | 55;
    }

    ~TerrorZoneSmallNodeVector()
    {
        TerrorZoneNode* const pEnd = pData + nSize;
        for (TerrorZoneNode* pNode = pData; pNode != pEnd; ++pNode)
        {
            sub_00000001413AE8D0(&pNode->tChildren);
        }

        if (!(nCapacity & 0x8000000000000000))
        {
            void* pAllocation = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct TerrorZoneLevelList
{
    void* pData;                                       // +0x00
    Size nSize;                                        // +0x08
};

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId);   // 0x000000014032C4A0
TerrorZoneNode* sub_00000001413AEBB0(void* pService, unsigned char nDataSet, TerrorZoneNodeVector* pNodes, int nLevelId);   // 0x00000001413AEBB0
void sub_00000001413B1100(TerrorZoneNode* pNode, unsigned char nDataSet, TerrorZoneLevelList* pOut, unsigned char bFlag);   // 0x00000001413B1100

// 0x00000001413AFBE0
void sub_00000001413AFBE0(void* pService, unsigned char nDataSet, Size nCount, const int* pLevels, TerrorZoneLevelList* pOut, unsigned char bFlag)
{
    pOut->nSize = 0;

    TerrorZoneSmallNodeVector tRoots;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const int nLevelId = pLevels[i];
        const D2LevelsTxt* pLevelsTxtRecord = DATATBLS_GetLevelsTxtRecord(nDataSet, nLevelId);
        const int nParentLevel = pLevelsTxtRecord->nParentLevel;
        if (nParentLevel > 0 && nParentLevel < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nLevelCount))
        {
            TerrorZoneNode& tNode = sub_00000001413AEBB0(pService, nDataSet, &tRoots, nParentLevel)->tChildren.emplace_back();
            tNode.nType = 1;
            tNode.nId = nLevelId;
        }
        else
        {
            TerrorZoneNode tNode;
            tNode.nType = 1;
            tNode.nId = nLevelId;
            tRoots.push_back(tNode);
            sub_00000001413AE8D0(&tNode.tChildren);
        }
    }

    TerrorZoneNode* const pEnd = tRoots.pData + tRoots.nSize;
    for (TerrorZoneNode* pNode = tRoots.pData; pNode != pEnd; ++pNode)
    {
        sub_00000001413B1100(pNode, nDataSet, pOut, bFlag);
    }
}
