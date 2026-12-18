// CUNIT_SyncFromServerUnit: copies the server unit's path state onto the client unit (single player).
// Body from Iblis-Codex's CUNIT_SyncFromServerUnit (1.14d 0x00465070, D2Client/UNIT/CUnit.cpp); D2R reads the
// unit through accessors, and adds the velocity-change notification to the skills manager's unit list.
extern "C" void* memcpy(void* pDst, const void* pSrc, unsigned long long nSize);

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SkillStrc;

struct D2FixedPointCoords
{
    char _unk0x00[0x8];
};

struct D2ClientCoords
{
    int nX;
    int nY;
};

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};

struct D2DirectionVector
{
    short nX0;
    short nY0;
    short nX1;
    short nY1;
};

struct D2DynamicPathStrc
{
    union
    {
        D2FixedPointCoords tPosition;                // +0x00
        struct
        {
            unsigned short wOffsetX;
            unsigned short wPosX;                    // +0x02
            unsigned short wOffsetY;
            unsigned short wPosY;                    // +0x06
        };
    };
    D2ClientCoords tClientCoords;                    // +0x08
    D2PathPointStrc tTargetCoord;                    // +0x10
    D2PathPointStrc tPrevTargetCoord;                // +0x14
    D2PathPointStrc tFinalTargetCoord;               // +0x18
    char _unk0x1C[0x14];
    int dwCurrentPointIdx;                           // +0x30
    int dwPathPoints;                                // +0x34
    char _unk0x38[0x14];
    int nVelocityChange;                             // +0x4C
    int nPathType;                                   // +0x50
    int nPrevPathType;                               // +0x54
    int dwUnitSize;                                  // +0x58
    char _unk0x5C[0x1C];
    int dwTargetType;                                // +0x78
    int dwTargetId;                                  // +0x7C
    char _unk0x80[0xC];
    unsigned char nSpeedParam;                       // +0x8C
    unsigned char nSpeed;                            // +0x8D
    D2DirectionVector tDirectionVector;              // +0x8E
    char _unk0x96[0xA];
    int dwVelocity;                                  // +0xA0
    int nPreviousVelocity;                           // +0xA4
    int dwMaxVelocity;                               // +0xA8
    int dwAcceleration;                              // +0xAC
    int dwAccelerationsCounter;                      // +0xB0
    char _unk0xB4[0x9];
    unsigned char bDistMax;                          // +0xBD
    unsigned char nIDAStarInitFScore;                // +0xBE
    unsigned char nStepNum;                          // +0xBF
    unsigned char nDistance;                         // +0xC0
    char _unk0xC1[0x3];
    int nDirOffset;                                  // +0xC4
    D2PathPointStrc PathPoints[78];                  // +0xC8
    int nSavedStepsCount;                            // +0x200
    D2PathPointStrc SavedSteps[10];                  // +0x204
};

struct D2SkillsManager
{
    char _unk0x00[0x168];
    char tUnitList168[0x8];                          // +0x168
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2UnitStrc* sub_0000000140429110(int nUnitType, int nUnitId);   // 0x0000000140429110
D2DynamicPathStrc* sub_000000014034AE80(D2UnitStrc* pUnit);   // 0x000000014034AE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
void sub_0000000140380D90(D2DynamicPathStrc* pPath, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140380D90
int UNITS_IsInMovingMode(D2UnitStrc* pUnit);   // 0x000000014034C390
D2SkillsManager* sub_0000000140362360();   // 0x0000000140362360
void sub_00000001400980E0(void* pContainer, D2UnitStrc* const& pUnit);   // 0x00000001400980E0
int sub_0000000140343240(D2DynamicPathStrc* pPath);   // 0x0000000140343240
void sub_00000001403425E0(D2DynamicPathStrc* pPath, int nFlag);   // 0x00000001403425E0
unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
int sub_00000001402F0750(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014009B660
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int SKILLS_GetFlags(D2SkillStrc* pSkill);   // 0x000000014033CC00
void SKILLS_SetFlags(D2SkillStrc* ptSkill, int nValue);   // 0x000000014033EC20
void sub_00000001403428B0(D2UnitStrc* pUnit, int bSet);   // 0x00000001403428B0

// 0x00000001400988B0
void CUNIT_SyncFromServerUnit(D2UnitStrc* pUnit)
{
    const int nUnitType = UNITS_GetUnitType(pUnit);
#line 3803 "D2Client\\src\\Unit\\CUnit.cpp"
    const int nUnitId = UNITS_GetUnitId(pUnit, __FILE__, __LINE__);
    D2UnitStrc* pServerUnit = sub_0000000140429110(nUnitType, UNITS_GetUnitId(pUnit, __FILE__, __LINE__));
    if (!pServerUnit)
        return;

    D2DynamicPathStrc* pSrc = sub_000000014034AE80(pServerUnit);
    D2DynamicPathStrc* pDst = sub_000000014034AE80(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return;

    const int nX = pSrc->wPosX;
    const int nY = pSrc->wPosY;
    if (nX != pDst->wPosX || nY != pDst->wPosY)
    {
        if (!COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY))
            return;

        sub_0000000140380D90(pDst, pUnit, pRoom, nX, nY);
    }

    pDst->tPosition = pSrc->tPosition;
    pDst->tClientCoords = pSrc->tClientCoords;
    pDst->dwCurrentPointIdx = pSrc->dwCurrentPointIdx;
    pDst->dwPathPoints = pSrc->dwPathPoints;
    pDst->nVelocityChange = pSrc->nVelocityChange;
    pDst->tTargetCoord = pSrc->tTargetCoord;
    pDst->tPrevTargetCoord = pSrc->tPrevTargetCoord;
    pDst->tFinalTargetCoord = pSrc->tFinalTargetCoord;
    pDst->dwTargetType = pSrc->dwTargetType;
    pDst->dwTargetId = pSrc->dwTargetId;
    pDst->nSpeedParam = pSrc->nSpeedParam;
    pDst->nSpeed = pSrc->nSpeed;
    if (pDst->dwVelocity != pSrc->dwVelocity)
    {
        pDst->dwVelocity = pSrc->dwVelocity;
        if (UNITS_GetUnitType(pUnit) == 0 && UNITS_IsInMovingMode(pUnit))
        {
            D2SkillsManager* pManager = sub_0000000140362360();
            D2UnitStrc* pKey = pUnit;
            sub_00000001400980E0(pManager->tUnitList168, pKey);
        }
    }
    pDst->nPreviousVelocity = pSrc->nPreviousVelocity;
    pDst->dwMaxVelocity = pSrc->dwMaxVelocity;
    pDst->dwAcceleration = pSrc->dwAcceleration;
    pDst->dwAccelerationsCounter = pSrc->dwAccelerationsCounter;
    pDst->bDistMax = pSrc->bDistMax;
    pDst->nIDAStarInitFScore = pSrc->nIDAStarInitFScore;
    pDst->nStepNum = pSrc->nStepNum;
    pDst->nDistance = pSrc->nDistance;
    pDst->nDirOffset = pSrc->nDirOffset;
    pDst->tDirectionVector = pSrc->tDirectionVector;

    if (pSrc->dwPathPoints)
        memcpy(pDst->PathPoints, pSrc->PathPoints, pSrc->dwPathPoints * sizeof(D2PathPointStrc));

    if (pSrc->nSavedStepsCount)
        memcpy(pDst->SavedSteps, pSrc->SavedSteps, pSrc->nSavedStepsCount * sizeof(D2PathPointStrc));

    pDst->nSavedStepsCount = pSrc->nSavedStepsCount;

    if (pSrc->nPathType != 8 && pSrc->nPathType != 11)
        pDst->nPathType = pSrc->nPathType;

    if (pSrc->nPrevPathType != 8 && pSrc->nPrevPathType != 11)
        pDst->nPrevPathType = pSrc->nPrevPathType;

    pDst->nPrevPathType = pSrc->nPrevPathType;
    pDst->dwUnitSize = pSrc->dwUnitSize;
    sub_00000001403425E0(pDst, sub_0000000140343240(pSrc));

    if (UNITS_GetUnitMode(pUnit) != UNITS_GetUnitMode(pServerUnit))
    {
        switch (UNITS_GetUnitType(pUnit))
        {
        case 0:
            switch (UNITS_GetUnitMode(pServerUnit))
            {
            case 2:
            case 6:
                switch (UNITS_GetUnitMode(pUnit))
                {
                case 1:
                case 5:
                    if (sub_00000001402F0750(UNITS_GetRoom(pUnit)))
                        UNITS_ChangeAnimMode(pUnit, 6);
                    else
                        UNITS_ChangeAnimMode(pUnit, 2);
                    break;
                }
                break;

            case 3:
                switch (UNITS_GetUnitMode(pUnit))
                {
                case 1:
                case 3:
                case 5:
                    UNITS_ChangeAnimMode(pUnit, 3);
                    break;
                }
                break;

            case 1:
            case 5:
                switch (UNITS_GetUnitMode(pUnit))
                {
                case 2:
                case 3:
                case 6:
                    if (sub_00000001402F0750(UNITS_GetRoom(pUnit)))
                        UNITS_ChangeAnimMode(pUnit, 5);
                    else
                        UNITS_ChangeAnimMode(pUnit, 1);
                    break;
                }
                break;

            case 18:
                break;

            default:
                if (UNITS_GetUnitMode(pUnit) != 19)
                {
                    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
                    D2SkillStrc* pServerSkill = UNITS_GetUsedSkill(pServerUnit);
                    if (!pSkill)
                        break;

                    if (pServerSkill && (SKILLS_GetFlags(pServerSkill) & 1) && !(SKILLS_GetFlags(pServerSkill) & 2))
                        break;

                    const int nFlags = SKILLS_GetFlags(pSkill);
                    if (!(nFlags & 1))
                        break;

                    SKILLS_SetFlags(pSkill, nFlags | 2);
                    sub_00000001403428B0(pUnit, 0);
                    return;
                }

                UNITS_ChangeAnimMode(pUnit, UNITS_GetUnitMode(pServerUnit));
                break;
            }
            break;

        case 1:
            switch (UNITS_GetUnitMode(pServerUnit))
            {
            case 1:
                switch (UNITS_GetUnitMode(pUnit))
                {
                case 2:
                case 15:
                    UNITS_ChangeAnimMode(pUnit, 1);
                    break;
                }
                break;

            case 2:
                if (UNITS_GetUnitMode(pUnit) == 1)
                    UNITS_ChangeAnimMode(pUnit, 2);
                break;

            case 15:
                if (UNITS_GetUnitMode(pUnit) == 1)
                    UNITS_ChangeAnimMode(pUnit, 15);
                break;
            }
            break;
        }
    }

    sub_00000001403428B0(pUnit, 0);
}
