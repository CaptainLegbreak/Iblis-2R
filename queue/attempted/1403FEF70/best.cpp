struct Game {char pad[0x106];unsigned char version;};
struct StatList;
struct Unit {int type,cls;char p8[0x80];StatList* stats;char p90[0x12d];unsigned char tableIndex;};
struct Record_1400DD730 {char bytes[0x70];int drain;};
struct Record_1400F94C0;
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
struct StatRecord;
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
void sub_0000000140254410(Unit*,int,int,unsigned short); // 0x0000000140254410
// iblis: differs actual submitted254410 definition proves unsigned short layer, overriding older int-layer declarations.
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}


#define D2_MAX(a,b) ((a)>(b)?(a):(b))
#define D2_MIN(a,b) ((a)<(b)?(a):(b))
inline int UnitClass(Unit* unit){if(!unit)return -1;return unit->cls;}
// Actual local93847 MISSMODE_SrvHit55_BaalInferno, Codex005ACB60; gameplay stat/missile dependencies only.
// 0x00000001403FEF70
int sub_00000001403FEF70(Game* game,Unit* missile,Unit* target){if(!target||target->type!=0)return 2;auto record=sub_00000001400DD730(game->version,UnitClass(missile));if(!record||record->drain<=0)return 1;auto stats=target->stats;if(!stats)return 1;auto info=sub_00000001400F94C0(target->tableIndex,8);if(!info)return 1;int mana=sub_0000000140250F10(stats,0x80000,(StatRecord*)info);if(mana<=0)return 1;int percentage=D2_MIN(D2_MAX(record->drain,1),100);int lost=DATATBLS_ApplyRatio(mana,percentage,100);lost=D2_MIN(D2_MAX(lost,1),mana);sub_0000000140254410(target,8,mana-lost,0);return 2;}
