struct Unit
{
    int type;                               // 0x00
    int classId;                            // 0x04
};
struct Game
{
    char pad[0x106];
    unsigned char version;                  // 0x106
};
struct Record_14006CAE0 { char aData[0x1fc]; };
struct Record_1401B7560 { char aData[0x2ec]; };
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
Unit* sub_0000000140365500(Game*,Unit*,int,int); // 0x0000000140365500
int sub_0000000140460530(Unit*,int); // 0x0000000140460530
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x0000000140256210
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x0000000140254410

static __forceinline void SetStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer)
{
    STATLIST_SetUnitStat(pUnit, nStat, nValue, nLayer);
}
static __forceinline int GetPercent(Record_1401B7560* pRecord)
{
    if (!pRecord)
        return 0;
    return *(int*)(pRecord->aData + 0x1cc);
}
// Whether one of the class ids is the monster this applies to.
static __forceinline bool HasClass(const int* pIds, int nCount)
{
    for (int i = 0; i < nCount; ++i)
        if (pIds[i] == 290)
            return true;
    return false;
}

// Lets the monster (class 290) that the unit targets take a share of the value: returns what is left of it, or with
// no value sets the monster's stat 6 from 0x140256210.
// 0x0000000140461AE0
int sub_0000000140461AE0(Game* game,Unit* source,int value)
{
    if (!source)
        return value;
    Unit* unit = sub_0000000140365500(game, source, 3, 0);
    if (!unit || unit->type != 1)
        return value;
    int id = unit->classId;
    if (!HasClass(&id, 1))
        return value;
    if (value)
    {
        Record_14006CAE0* monster = sub_000000014006CAE0(game->version, id);
        if (monster)
        {
            short type = *(short*)(monster->aData + 0x1c4);
            if (type >= 0)
                value -= sub_0000000140460530(unit, GetPercent(sub_000000014006CD90(game->version, type)) * value / 100);
        }
    }
    else
        SetStat(unit, 6, STATLIST_GetMaxLifeFromUnit(unit), 0);
    return value;
}
