struct D2UnitStrc
{
    char _unk0x00[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

struct Entry_1400ED220
{
    int nIndex;                             // 0x00
    char _unk0x04[0xB4];
};

struct Registry_1400ED220
{
    char _unk0x000[0xD4C];
    Entry_1400ED220 aEntries[1];            // 0xD4C
};

struct Record_1400ED220
{
    char _unk0x00[0x32];
    unsigned char nFlags;                   // 0x32
};

struct Skill_1400ED220
{
    char _unk0x000[0x25];
    unsigned char nFlags25;                 // 0x25
    char _unk0x026[0x20B];
    unsigned char nTargetMode;              // 0x231
};

struct Level_1400ED220
{
    char _unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct RoomEx_1400ED220
{
    char _unk0x00[0x90];
    Level_1400ED220* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    RoomEx_1400ED220* pRoomEx;              // 0x18
};

Registry_1400ED220* sub_00000001400D4F90();   // 0x00000001400D4F90
// iblis: differs the registry is seen through this caller's own layout
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
// iblis: differs the unit is seen through this caller's own layout
int sub_00000001400744E0(D2UnitStrc* pUnit);   // 0x00000001400744E0
Record_1400ED220* sub_00000001400D81C0(Registry_1400ED220* p, int nIndex);   // 0x00000001400D81C0
// iblis: differs the record is seen through this caller's own layout
Skill_1400ED220* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
// iblis: differs the record is seen through this caller's own layout
int sub_00000001402948B0(int nX, int nY, D2UnitStrc* pUnit, unsigned int nMask);   // 0x00000001402948B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
D2ActiveRoomStrc* sub_000000014029DA80(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80

static inline Skill_1400ED220* GetUnitSkill(D2UnitStrc* pUnit)
{
    Registry_1400ED220* pRegistry = sub_00000001400D4F90();
    unsigned int nSlot = sub_00000001400744E0(pUnit);
    Entry_1400ED220* pEntry = &pRegistry->aEntries[nSlot];
    return sub_000000014006CD90(!pUnit ? 0 : pUnit->tableIndex, pEntry->nIndex);
}

static inline bool IsRoomAllowed(D2UnitStrc* pUnit, int nX, int nY)
{
    Skill_1400ED220* pSkill = GetUnitSkill(pUnit);
    if (!pSkill)
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return false;
    D2ActiveRoomStrc* pTarget = sub_000000014029DA80(pRoom, nX, nY);
    if (!pTarget)
        return false;
    if (pSkill->nFlags25 & 1)
        return true;
    switch (pTarget->pRoomEx->pLevel->nLevelId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return false;
    }
    return true;
}

// 0x00000001400ED220
bool sub_00000001400ED220(void* pUnused, unsigned int nId, float fX, float fY)
{
    Registry_1400ED220* pRegistry = sub_00000001400D4F90();
    D2UnitStrc* pUnit = sub_0000000140073B10(nId);
    int nX = (int)fX;
    int nY = (int)fY;
    bool bResult = true;

    Record_1400ED220* pRecord = sub_00000001400D81C0(pRegistry, pRegistry->aEntries[nId].nIndex);
    if (pRecord)
    {
        unsigned char nFlags = pRecord->nFlags;
        if (nFlags & 1)
        {
            Skill_1400ED220* pSkill = GetUnitSkill(pUnit);
            if (!pSkill)
            {
                bResult = false;
            }
            else if (pSkill->nTargetMode)
            {
                unsigned int nMask;
                switch (pSkill->nTargetMode)
                {
                case 1: nMask = 4; break;
                case 2: nMask = 0x1C09; break;
                case 3: nMask = 0x180; break;
                case 4: nMask = 0x804; break;
                case 5: nMask = 0x805; break;
                default: nMask = 0; break;
                }
                if (nMask)
                    bResult = sub_00000001402948B0(nX, nY, pUnit, nMask) != 0;
                else
                    bResult = false;
            }
        }

        if (nFlags & 2)
            return IsRoomAllowed(pUnit, nX, nY) & bResult;
    }
    return bResult;
}
