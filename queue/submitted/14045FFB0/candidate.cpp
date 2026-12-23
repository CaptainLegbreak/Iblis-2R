#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc;

struct D2MinionListStrc
{
    unsigned int dwMinionGUID;              // 0x00
    D2MinionListStrc* pNext;                // 0x08
};

struct D2AiControlStrc
{
    char _unk0x00[0x38];
    unsigned short nAiFlags;                  // 0x38
    char _unk0x3A[0x60 - 0x3A];
    D2GameStrc* pGame;                      // 0x60
    unsigned int dwOwnerGUIDEx;            // 0x68
    int dwOwnerTypeEx;                   // 0x6C
    D2MinionListStrc* pMinionList;          // 0x70
};

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};

struct D2DynamicPathStrc
{
    char _unk0x00[0x02];
    unsigned short wPosX;                   // 0x02
    char _unk0x04[0x02];
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x80 - 0x08];
    float fUnitSize;                        // 0x80
    float fNewDirection;                    // 0x84
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nXPos;                              // 0x10
    int nYPos;                              // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    char _unk0x0C[0x10 - 0x0C];
    D2MonsterDataStrc* pMonsterData;        // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
    char _unk0x40[0x124 - 0x40];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx2;                 // 0x128
    int dwOwnerGUID;                        // 0x12C
};

struct D2FixedPointStrc
{
    unsigned int nX;                        // 0x00
    unsigned int nY;                        // 0x04
};

struct IHeap_14035C2D0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};

struct HeapInit_1407D0100;
struct IAllocator_415AEB00;

extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100
extern const int g_0000000141733F00[12];   // 0x0000000141733F00
extern const int g_0000000141733F30[12];   // 0x0000000141733F30
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750
D2UnitStrc* sub_000000014045FD40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nSkill, int nLevel, int nArg7);   // 0x000000014045FD40
void sub_0000000140281150(D2UnitStrc* pUnit, D2UnitStrc* pOwner);   // 0x0000000140281150
// iblis: differs the same object, seen through the types this unit names
void sub_000000014028BD30(D2FixedPointStrc tStart, D2FixedPointStrc tTarget, D2FixedPointStrc* pOutput, unsigned int* pDirection);   // 0x000000014028BD30
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline IHeap_14035C2D0* GetHeap()
{
    sub_00000001407D0100();
    return reinterpret_cast<IHeap_14035C2D0*>(reinterpret_cast<char*>(&allocator));
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (!pUnit->pMonsterData)
    {
        return nullptr;
    }
    return pUnit->pMonsterData->pAiControl;
}

inline void AIGENERAL_SetOwnerData(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nOwnerId, int nOwnerType, int bFlag1, int bFlag2)
{
    if (pUnit->dwUnitType == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pUnit);
        if (bFlag1)
        {
            pAiControl->nAiFlags |= 1;
        }
        else
        {
            pAiControl->nAiFlags &= ~1;
        }
        if (bFlag2)
        {
        // non-original: a loop that does nothing; with it the owner's flags are changed in a register and stored once
        for (int nNone = 0; nNone < 0; ++nNone)
        {
        }
            pAiControl->nAiFlags |= 2;
        }
        else
        {
            pAiControl->nAiFlags &= ~2;
        }
        pAiControl->dwOwnerGUIDEx = nOwnerId;
        pAiControl->dwOwnerTypeEx = nOwnerType;
        pAiControl->pGame = pGame;
    }
}

inline void AIGENERAL_AllocMinionList(D2UnitStrc* pOwner, D2UnitStrc* pMinion)
{
    if (pOwner->dwUnitType == 1)
    {
        D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pOwner);
        D2MinionListStrc* pMinionList = static_cast<D2MinionListStrc*>(GetHeap()->Alloc(sizeof(D2MinionListStrc), 16));
        *pMinionList = D2MinionListStrc();
        pMinionList->dwMinionGUID = pMinion->dwUnitId;
        if (pAiControl->pMinionList)
        {
            pMinionList->pNext = pAiControl->pMinionList;
        }
        pAiControl->pMinionList = pMinionList;
    }
}

__forceinline int UNITS_GetUnitXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->wPosX;
        }
        return 0;
    }
}

__forceinline int UNITS_GetUnitYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
        {
            return pUnit->pDynamicPath->wPosY;
        }
        return 0;
    }
}

inline unsigned int PATH_ComputeDirection(int nX1, int nY1, int nX2, int nY2)
{
    D2FixedPointStrc tCoords;
    unsigned int nDirection;
    D2FixedPointStrc tStart;
    D2FixedPointStrc tTarget;
    tStart.nX = (nX1 << 16) + 0x8000;
    tStart.nY = (nY1 << 16) + 0x8000;
    tTarget.nX = (nX2 << 16) + 0x8000;
    tTarget.nY = (nY2 << 16) + 0x8000;
    sub_000000014028BD30(tStart, tTarget, &tCoords, &nDirection);
    return nDirection;
}

inline void PATH_SetDirection(D2DynamicPathStrc* pDynamicPath, unsigned char nDirection)
{
    if (pDynamicPath)
    {
        const float fDirection = static_cast<float>(static_cast<unsigned char>(nDirection & 0x3F));
        pDynamicPath->fUnitSize = fDirection;
        pDynamicPath->fNewDirection = fDirection;
    }
}

inline void UNITS_SetDirection(D2UnitStrc* pUnit, unsigned char nDirection)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    PATH_SetDirection(pUnit->pDynamicPath, nDirection);
}

__forceinline int UNITS_GetOwnerGUID(D2UnitStrc* pUnit)
{
    int nOwnerGUID = -1;
    if (pUnit)
    {
        nOwnerGUID = pUnit->dwOwnerGUID;
    }
    return nOwnerGUID;
}

// Bone prison: twelve bone walls in a ring around the target, the first of them the owner of the others.
// After Iblis-Codex's SKILLS_SrvDo062_BonePrison.
// 0x000000014045FFB0
int SKILLS_SrvDo062_BonePrison(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nTargetX;
    int nTargetY;
    {
        int nY;
        int nX;
        if (!sub_00000001403B4750(pGame, pUnit, &nX, &nY))
        {
            return 0;
        }
        nTargetX = nX;
        nTargetY = nY;
    }

    if (pUnit)
    {
        pUnit->dwFlags |= 0x40;
    }

    D2UnitStrc* pOwner = nullptr;
    for (int i = 0; i < 12; ++i)
    {
        D2UnitStrc* pPet = sub_000000014045FD40(pGame, pUnit, nTargetX + g_0000000141733F30[i], nTargetY + g_0000000141733F00[i], nSkillId, nSkillLevel, UNITS_GetOwnerGUID(pUnit));
        if (pPet)
        {
            if (!pOwner)
            {
                pOwner = pPet;
                AIGENERAL_SetOwnerData(pGame, pPet, !pUnit ? 0xFFFFFFFF : pUnit->dwUnitId, !pUnit ? 6 : pUnit->dwUnitType, 0, 1);
            }
            else
            {
                AIGENERAL_SetOwnerData(pGame, pPet, pOwner->dwUnitId, pOwner->dwUnitType, 0, 0);
                AIGENERAL_AllocMinionList(pOwner, pPet);
            }

            sub_0000000140281150(pPet, pUnit);
            UNITS_SetDirection(pPet, static_cast<unsigned char>(PATH_ComputeDirection(UNITS_GetUnitXPosition(pPet), UNITS_GetUnitYPosition(pPet), nTargetX, nTargetY)));
        }
    }

    return 1;
}
