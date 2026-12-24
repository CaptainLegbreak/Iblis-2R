#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2SkillsTxt;
struct Inventory;
struct Grid;
struct Info;

struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
    char p002[0x86];
    int dwCalc0x88;                         // 0x88
    int dwCalc0x8c;                         // 0x8c
    int dwCalc0x90;                         // 0x90
    int nField0x94;                         // 0x94
    char p098[0x1e];
    short w0xb6;                            // 0xb6
    unsigned char b0xb8;                    // 0xb8
    char p0b9[0x5f];
    short w0x118;                           // 0x118
    char p11a[0xa];
    int dwCalc0x124;                        // 0x124
};

struct D2SkillNodeStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillNodeStrc* pNext;                 // 0x08
    char p010[0x4];
    int dwFlags;                            // 0x14
    char p018[0x2c];
    int dwOwnerGUID;                        // 0x44
};

struct D2SkillListStrc
{
    D2SkillNodeStrc* pFirst;                // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char p004[0x8];
    int mode;                               // 0x0c
    char p010[0x18];
    unsigned int nSeedLow;                  // 0x28
    unsigned int nSeedHigh;                 // 0x2c
    char p030[0xd0];
    D2SkillListStrc* pSkillList;            // 0x100
    char p108[0x1c];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int dwSecondaryFlags;          // 0x128
};

struct Inventory
{
    unsigned int nSignature;                // 0x00
    char p004[0x1c];
};

struct Grid
{
    char p000[0x18];
    D2UnitStrc** pSlots;                    // 0x18
};

struct Info
{
    unsigned char nWidth;
    unsigned char nHeight;
};

struct D2DataTablesStrc2
{
    char p000[0x11f0];
    int nCount0x11f0;                       // 0x11f0
};
struct D2DataTablesSlotStrc2
{
    D2DataTablesStrc2* pTables;             // 0x00
    void* pUnused;                          // 0x08
};

extern Info g_0000000141995918;             // 0x0000000141995918
extern D2DataTablesSlotStrc2 g_0000000141E14C40[]; // 0x0000000141E14C40

const D2SkillsTxt* sub_000000014006CD90(unsigned char nItemsTxtVersion, int nSkillId); // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nItemsTxtVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001402C1610
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nType, int nId); // 0x00000001403772D0
Inventory* sub_000000014027D6D0(D2UnitStrc* pUnit); // 0x000000014027D6D0
Grid* sub_0000000140285100(Inventory* pInventory, size_t nIndex, const Info* pInfo); // 0x0000000140285100
int sub_0000000140284320(D2UnitStrc* pUnit); // 0x0000000140284320
bool sub_0000000140280BD0(D2UnitStrc* pUnit); // 0x0000000140280BD0
bool sub_00000001402820E0(D2UnitStrc* pUnit, bool bFlag, D2UnitStrc* pItem1, D2UnitStrc* pItem2, unsigned short nB8, int nB6); // 0x00000001402820E0
int sub_000000014046AEC0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, D2UnitStrc* pTarget, int nFlag); // 0x000000014046AEC0

// 0x00000001403B72B0
int sub_00000001403B72B0(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget,
    int nUnused5, int nSkillId, int nSkillLevel, int nOwnerGUID, int* pCoords)
{
    if (!pUnit || !pTarget)
        return 0;

    const D2SkillsTxt* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkillId);
    if (!pSkillsTxt)
        return 0;

    if (sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc0x90, nSkillId, nSkillLevel) != 0)
    {
        D2UnitStrc* pTemp = pUnit;
        pUnit = pTarget;
        pTarget = pTemp;
    }

    if (pTarget->dwUnitType != 0 && pTarget->dwUnitType != 1)
        return 0;

    if (pSkillsTxt->nField0x94 != 0)
    {
        D2UnitStrc* pFound = sub_00000001403772D0(pGame, pCoords[0], pCoords[1]);
        if (!pFound)
            return 0;
        if (pFound->dwFlagEx & 0x10000)
            return 0;
        if (pFound->dwUnitType == 0)
        {
            if (pFound->mode == 0 || pFound->mode == 17)
                return 0;
        }
        else if (pFound->dwUnitType == 1)
        {
            if (pFound->mode == 0 || pFound->mode == 12)
                return 0;
        }
        else if (pFound->dwSecondaryFlags & 0x4000000)
        {
            return 0;
        }
        pUnit = pFound;
    }
    else
    {
        D2UnitStrc* volatile pCheck = pUnit;
        D2_ASSERT(pCheck);
    }

    D2SkillListStrc* pList = pUnit->pSkillList;
    if (!pList)
        return 0;
    D2SkillNodeStrc* pNode = pList->pFirst;
    if (!pNode)
        return 0;
    while (pNode)
    {
        if (pNode->pSkillsTxt && pNode->pSkillsTxt->nSkillId == nSkillId && pNode->dwOwnerGUID == -1)
            break;
        pNode = pNode->pNext;
    }
    if (!pNode)
        return 0;

    if (pNode->dwFlags & 0x4000)
        return 0;

    short nEventId = pSkillsTxt->w0x118;
    if (nEventId < 0)
        return 0;

    unsigned char nVersion = pGame->nItemsTxtVersion;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    int nCount = g_0000000141E14C40[nVersion].pTables->nCount0x11f0;
    if (nEventId >= nCount)
        return 0;

    int nLevel = nSkillLevel >= 0 ? nSkillLevel : 1;

    int nRoll = sub_00000001402C1610(nVersion, pUnit, pSkillsTxt->dwCalc0x88, nSkillId, nLevel);
    unsigned long long nSeed = (unsigned long long)pUnit->nSeedLow * 0x6ac690c5ULL + pUnit->nSeedHigh;
    pUnit->nSeedLow = (unsigned int)nSeed;
    pUnit->nSeedHigh = (unsigned int)(nSeed >> 32);
    if (nRoll < (int)((unsigned int)nSeed % 100))
        return 0;

    int nValue = sub_00000001402C1610(nVersion, pUnit, pSkillsTxt->dwCalc0x8c, nSkillId, nLevel);
    if (nValue > 0)
    {
        short nB6 = pSkillsTxt->w0xb6;
        unsigned char nB8 = pSkillsTxt->b0xb8;
        Inventory* pInventory = sub_000000014027D6D0(pUnit);
        D2UnitStrc* pItem1 = nullptr;
        D2UnitStrc* pItem2 = nullptr;
        if (pInventory)
        {
            if (pInventory->nSignature == 0x1020304)
            {
                Grid* pGrid = sub_0000000140285100(pInventory, 0, &g_0000000141995918);
                if (pGrid)
                    pItem1 = pGrid->pSlots[5];
            }
            if (pInventory->nSignature == 0x1020304)
            {
                Grid* pGrid = sub_0000000140285100(pInventory, 0, &g_0000000141995918);
                if (pGrid)
                    pItem2 = pGrid->pSlots[4];
            }
        }
        bool bFlag = false;
        if (sub_0000000140284320(pUnit))
        {
            if (sub_0000000140280BD0(pUnit))
                bFlag = true;
        }
        if (!sub_00000001402820E0(pUnit, bFlag, pItem1, pItem2, nB8, nB6))
            return 0;
    }

    pNode->dwFlags |= 0x4000;
    int nDamage = sub_00000001402C1610(nVersion, pUnit, pSkillsTxt->dwCalc0x124, nSkillId, nLevel);
    sub_000000014046AEC0(pUnit, nEventId, nDamage, pTarget, 0);
    pNode->dwFlags &= ~0x4000;
    return 1;
}
