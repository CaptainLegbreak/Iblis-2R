#include "D2Assert.h"
struct Unit{char pad[0x1bd];unsigned char version;};struct StatList;
struct Record{char pad[0xBA];short passiveStat[14];char padD6[2];int passiveCalc[14];};
struct Tables{char pad[0x1298];int statCount;};struct D2DataTablesSlotStrc{Tables* tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void sub_000000014027FE50(Unit*,const char*,int); // 0x000000014027FE50
int sub_00000001402C1610(unsigned char,Unit*,int,int,int); // 0x00000001402C1610
// iblis: differs actual ordinary Unit prefix projection of canonical Object_1402019A0; same unit pointer ABI established by complete SkillDruid source.
inline int StatCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables->statCount;}
// Apply up to fourteen calculated passive stats from the skill record.
// 0x0000000140466EB0
void sub_0000000140466EB0(Unit*u,StatList*list,Record*record,int skill,int level){
    if (!u || !list)
        return;
    unsigned char version = u->version;
    if (!record)
        record = (Record*)sub_000000014006CD90(version, skill);
    if (!record)
        return;
    for (long long i = 0; i < 14; ++i)
    {
        int stat = record->passiveStat[i];
        if (stat >= 0 && stat < StatCount(version) && sub_00000001400F94C0(version, stat))
        {
            int value = sub_00000001402C1610(version, u, record->passiveCalc[i], skill, level);
            if (value)
            {
                STATLIST_SetStatValue(version, list, stat, value, 0);
                if (stat == 68)
                    STATLIST_SetStatValue(version, list, 69, value, 0);
            }
        }
    }
    sub_000000014027FE50(u, g_00000001415F6C40, 0);
}
