struct StatList;struct StatRecord;struct Record_1400F94C0;
struct PlayerData_1403D5120{void* pName;char p8[0x12];unsigned char flags;};
struct Unit{int type,classId;char p8[8];PlayerData_1403D5120*data;char p18[0x88-0x18];StatList*stats;char p90[0xD8-0x90];void* pD8;char pE0[0x1BD-0xE0];unsigned char version;};
Record_1400F94C0* StatCost(unsigned char,int); // 0x00000001400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
inline int GetUnitBaseStat(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto record=StatCost(u->version,stat);if(!record)return 0;if(!u->stats)return 0;return BaseStat(u->stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int UnitStat(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto record=StatCost(u->version,stat);if(!record)return 0;return GetTotal(list,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
// 0x00000001403D5120
void sub_00000001403D5120(Unit* unit)
{
    if (!unit || unit->type != 1 || !unit->pD8)
        return;
    PlayerData_1403D5120* data = unit->data;
    if (!data || !data->pName)
        return;
    int level, experience;
    if (data->flags & 4) {
        level = UnitStat(unit, 12, 0) + 2;
        experience = GetUnitBaseStat(unit, 13, 0) * 3;
    } else {
        level = UnitStat(unit, 12, 0) + 3;
        experience = GetUnitBaseStat(unit, 13, 0) * 5;
    }
    SetStat(unit, 12, level, 0);
    SetStat(unit, 13, experience, 0);
}
