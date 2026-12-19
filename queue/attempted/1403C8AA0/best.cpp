// Source: supported Codex SkillItem.cpp callbacks20/21 and SkillItem_005FD850 cast APIs.
// Positive identity: exact fixed skill-event table14164C5B0 ordinals20/21 plus full current flow.
#include "D2Assert.h"
struct Game{char gap[0x106];unsigned char version;};struct StatList;
struct Seed{unsigned low,high;};
struct D2UnitStrc{int type;char gap4[0x24];Seed seed;char gap30[0x58];StatList*stats;char gap90[0x94];unsigned flags,flagsEx,context;char gap130[0x8d];unsigned char version;};
struct Damage{unsigned hitFlags;unsigned short resultFlags;};
struct Record_1401B7560{char gap[0x27];unsigned char itemTargetFlags;char tail[0x2ec-0x28];};
struct D2DataTablesStrc{char gap[0x14f0];int skillShift,skillMask;};struct D2DataTablesSlotStrc{D2DataTablesStrc*data;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141E14C40
int sub_0000000140254600(D2UnitStrc*,int,unsigned short); // 0x140254600
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs Complete supported6CD90 source returns this 0x2EC skill-record pointer; older void-pointer declarations are opaque physical return views.
int sub_000000014027DA70(D2UnitStrc*); // 0x14027DA70
int sub_000000014027DAD0(D2UnitStrc*); // 0x14027DAD0
int sub_000000014046AEC0(D2UnitStrc*,int,int,D2UnitStrc*,int); // 0x14046AEC0
int sub_000000014046B0D0(D2UnitStrc*,int,int,int,int,int); // 0x14046B0D0
// Partial read-only views of proved retail versioned encoding/record fields.
__forceinline D2DataTablesStrc* Data(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].data;}
// Actual Seed64 -> SeedLimited UINT32 -> ItemsLimited UINT32 layers, source SkillAss.cpp2460/2478 and D2MOO.
inline unsigned long long Roll64(Seed*s){unsigned long long n=0x6ac690c5ull*s->low+s->high;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
inline unsigned SeedLimited(Seed*s,int maximum){if(maximum>0){if((maximum-1)&maximum)return (unsigned)Roll64(s)%maximum;return Roll64(s)&(maximum-1);}return 0;}
inline unsigned ItemsLimited(Seed*s,int maximum){return SeedLimited(s,maximum);}
// Non-original semantic wrappers for the retail scoped item-trigger flag, which surrounds opaque ordinary casts.
// No cast/network helper body is reconstructed. Position snapshots retain the source's normal right-to-left argument evaluation.
inline void CastTarget(D2UnitStrc*actor,int id,int level,D2UnitStrc*target,int effect){actor->flagsEx|=0x10000000;sub_000000014046AEC0(actor,id,level,target,effect);actor->flagsEx&=~0x10000000u;}
inline void CastCurrentPosition(D2UnitStrc*actor,int id,int level,int effect){actor->flagsEx|=0x10000000;int y=sub_000000014027DAD0(actor);int x=sub_000000014027DA70(actor);sub_000000014046B0D0(actor,id,level,x,y,effect);actor->flagsEx&=~0x10000000u;}

// 0x1403C8AA0
int sub_00000001403C8AA0(Game*game,int event,D2UnitStrc*attacker,D2UnitStrc*target,Damage*damage,int skillId,int skillLevel){
 if(!attacker)return 0;
 const int chance=sub_0000000140254600(attacker,static_cast<unsigned>(skillId)>>16,static_cast<unsigned short>(skillId));if(chance<=0)return 0;
 // Non-original local ordering: validate encoding data before decoding the packed layer.
 auto data=Data(game->version);const int layer=static_cast<unsigned short>(skillId);const int triggeredId=layer>>data->skillShift;const int triggeredLevel=layer&data->skillMask;
 if(!damage)return 0;if(!(damage->resultFlags&4))return 0;
 if((int)ItemsLimited(&attacker->seed,100)>=chance)return 0;
 if(!sub_000000014006CD90(game->version,triggeredId))return 0;
 if(!target)CastCurrentPosition(attacker,triggeredId,triggeredLevel,0);
 else CastTarget(attacker,triggeredId,triggeredLevel,target,0);
 return 1;
}
