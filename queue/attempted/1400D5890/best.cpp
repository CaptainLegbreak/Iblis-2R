struct D2UnitStrc
{
    char _unk0x00[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};

struct Entry_1400D5890
{
    int nIndex;                             // 0x00
    char _unk0x04[0xB4];
};

struct Registry_1400D5890
{
    char _unk0x000[0xD4C];
    Entry_1400D5890 aEntries[1];            // 0xD4C
};

struct Record_1400D5890
{
    char _unk0x00[0x32];
    unsigned char nFlags;                   // 0x32
};

struct Skill_1400D5890
{
    char _unk0x000[0x25];
    unsigned char nFlags25;                 // 0x25
    char _unk0x026[0x20B];
    unsigned char nTargetMode;              // 0x231
};

struct Level_1400D5890
{
    char _unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};

struct RoomEx_1400D5890
{
    char _unk0x00[0x90];
    Level_1400D5890* pLevel;                // 0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    RoomEx_1400D5890* pRoomEx;              // 0x18
};

Registry_1400D5890* sub_00000001400BD800();   // 0x00000001400BD800
// iblis: differs the registry is seen through this caller's own layout
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
// iblis: differs the unit is seen through this caller's own layout
int sub_00000001400677B0(D2UnitStrc* pUnit);   // 0x00000001400677B0
Record_1400D5890* sub_00000001400C09B0(Registry_1400D5890* p, int nIndex);   // 0x00000001400C09B0
// iblis: differs the record is seen through this caller's own layout
Skill_1400D5890* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// iblis: differs the record is seen through this caller's own layout
int sub_000000014024D8F0(int nX, int nY, D2UnitStrc* pUnit, unsigned int nMask);   // 0x000000014024D8F0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2ActiveRoomStrc* sub_0000000140255D60(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60

static inline Skill_1400D5890* GetUnitSkill(D2UnitStrc* pUnit)
{
    Registry_1400D5890* pRegistry = sub_00000001400BD800();
    unsigned int nSlot = sub_00000001400677B0(pUnit);
    Entry_1400D5890* pEntry = &pRegistry->aEntries[nSlot];
    return sub_0000000140067390(!pUnit ? 0 : pUnit->tableIndex, pEntry->nIndex);
}

static inline bool IsRoomAllowed(D2UnitStrc* pUnit, int nX, int nY)
{
    Skill_1400D5890* pSkill = GetUnitSkill(pUnit);
    if (!pSkill)
        return false;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
        return false;
    D2ActiveRoomStrc* pTarget = sub_0000000140255D60(pRoom, nX, nY);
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

// 0x00000001400D5890
bool sub_00000001400D5890(void* pUnused, unsigned int nId, float fX, float fY)
{
    Registry_1400D5890* pRegistry = sub_00000001400BD800();
    D2UnitStrc* pUnit = sub_000000014006B290(nId);
    int nX = (int)fX;
    int nY = (int)fY;
    bool bResult = true;

    Record_1400D5890* pRecord = sub_00000001400C09B0(pRegistry, pRegistry->aEntries[nId].nIndex);
    if (pRecord)
    {
        unsigned char nFlags = pRecord->nFlags;
        if (nFlags & 1)
        {
            Skill_1400D5890* pSkill = GetUnitSkill(pUnit);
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
                    bResult = sub_000000014024D8F0(nX, nY, pUnit, nMask) != 0;
                else
                    bResult = false;
            }
        }

        if (nFlags & 2)
            return IsRoomAllowed(pUnit, nX, nY) & bResult;
    }
    return bResult;
}
