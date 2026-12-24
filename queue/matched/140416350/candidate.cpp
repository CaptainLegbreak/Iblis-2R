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
struct Record_1400670E0 { char aData[0x1fc]; };
struct Record_1401B7560 { char aData[0x2ec]; };
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390
Unit* sub_000000014031A090(Game*,Unit*,int,int); // 0x000000014031A090
int sub_0000000140414DB0(Unit*,int); // 0x0000000140414DB0
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x000000014020FA50
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0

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
// no value sets the monster's stat 6 from 0x14020FA50.
// 0x0000000140416350
int sub_0000000140416350(Game* game,Unit* source,int value)
{
    if (!source)
        return value;
    Unit* unit = sub_000000014031A090(game, source, 3, 0);
    if (!unit || unit->type != 1)
        return value;
    int id = unit->classId;
    if (!HasClass(&id, 1))
        return value;
    if (value)
    {
        Record_1400670E0* monster = sub_00000001400670E0(game->version, id);
        if (monster)
        {
            short type = *(short*)(monster->aData + 0x1c4);
            if (type >= 0)
                value -= sub_0000000140414DB0(unit, GetPercent(sub_0000000140067390(game->version, type)) * value / 100);
        }
    }
    else
        SetStat(unit, 6, STATLIST_GetMaxLifeFromUnit(unit), 0);
    return value;
}
