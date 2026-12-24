#include "D2Assert.h"
// Whether a level group node counts as complete: a node marked complete is; otherwise every child group must be
// complete, and the share of completed children against the group's level count must reach the group's
// LevelGroups CompleteThreshold (a percentage above zero).
typedef unsigned char uint8_t;

struct LevelGroup_140BAEB30
{
    int nId;                                // 0x00
    int nParent;                            // 0x04
    int nCompleteThreshold;                 // 0x08
    int nEffect;                            // 0x0C
    unsigned short wNameString;             // 0x10
    unsigned short wPad;                    // 0x12
    unsigned int nLevels;                   // 0x14
};

struct D2DataTablesStrc
{
    char unk0x00[0x1480];
    LevelGroup_140BAEB30* pLevelGroups;     // 0x14A0
    unsigned long long nLevelGroups;        // 0x14A8
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct GroupNode_140BAEB30
{
    bool bComplete;                         // 0x00
    int nGroupId;                           // 0x04
    GroupNode_140BAEB30* pChildren;         // 0x08
    unsigned long long nChildren;           // 0x10
    unsigned long long nCapacity;           // 0x18
};

inline LevelGroup_140BAEB30* GetLevelGroup_140BAEB30(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    LevelGroup_140BAEB30* pResult = nullptr;
    if (nId > 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if (nId < (int)pDataTables->nLevelGroups)
            pResult = &pDataTables->pLevelGroups[nId];
    }
    return pResult;
}

// 0x0000000140BAEB30
bool sub_0000000140BAEB30(GroupNode_140BAEB30* pNode, uint8_t nVersion)
{
    if (!pNode->bComplete)
    {
        unsigned int nCompleted = 0;
        for (GroupNode_140BAEB30* pChild = pNode->pChildren, *pEnd = pNode->pChildren + pNode->nChildren; pChild != pEnd; ++pChild)
        {
            if (!sub_0000000140BAEB30(pChild, nVersion))
                return false;
            ++nCompleted;
        }

        LevelGroup_140BAEB30* pGroup = GetLevelGroup_140BAEB30(nVersion, pNode->nGroupId);
        const float fThreshold = (float)pGroup->nCompleteThreshold / 100.0f;
        if (fThreshold <= 0.0f || fThreshold > (float)nCompleted / (float)pGroup->nLevels)
            return false;
    }
    return true;
}
