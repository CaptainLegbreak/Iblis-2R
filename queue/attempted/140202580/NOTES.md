
## 2r-lanes0406-esk (esk), 2026-12-19 16:12:21

Whole source identity from validatedClientDo12/13 and fullprimary SkillDesc4434/4473; actual record fields24flags/74stat/A0state/162overlay/164sound, states2D0/statcost1298, canonicalGetList254A60/GetRecordF94/ListBase250EA0 fullactualtypes from exact200DF0. OverlayactualSEVENinputs independentlyverifiedexact1FFA40, sound5actualslots retained. No protecteddirecttarget; allhelperspositiveordinarysource APIs, opaqueunchanged. AllTHREEincoming sourceinputs retained.
Three bounded semantic bodies: literalprimarycompoundcondition; namedstate-range boundary preservinglazyassert/acceptedindexdomain; labelledactualtwo-amount PODreturn grouping andearlydefaultguards. Neither newboundarysolved; no broadRA/width/grammarsearch, no padding/fakeformals/qualifiers/barriers/extrauses/aliases/flags. Retained literalfirstsourcefullycorrect below; automaticrawmetric maypreferstate-range helper despiteworse normalizedbody, toolrecordsunchanged. Exact GetTables/ListStat helpers reusedhonestly, not IPRAclobber claims.
12 baseline409normalized/native412: all downstream instructions same; earlystate/count rolesECX/EDX vsnativeR8table/ECXstate missing copyandoneREX. Statehelper408, POD457 worse.
13 baseline394normalized/native409: additionallynative has duplicateddefaultoverlay/soundloads in flagfalse vsinvalidotherguards; literalcompoundconditionmergesfallback. Statehelper389,POD401 allwrongprefix/layout. No new originalhelperidentity/frame contract established; stopboundedratherthan inventing effects. Fullpinnedimage/stocknormalizer unchanged.
```cpp
#include "D2Assert.h"
struct Unit{char prefix[0x1BD];unsigned char version;};
struct SkillRecord{char prefix[0x24];unsigned flags;char gap28[0x4C];short auraStat;char gap76[0x2A];short auraState;char gapA2[0xC0];short overlay,sound;};
struct Tables{char prefix[0x2D0];int statesCount;char gap2D4[0xFC4];int statsCount;};

struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16B dataset slots and states2D0/statcost1298 projection.
SkillRecord*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs actual current Skill row flags24/stat74/stateA0/missiles13E projection.
struct Unit_140254A60;struct Entry_140254A60;struct StatList;struct StatRecord;struct Record_1400F94C0;
Entry_140254A60*sub_0000000140254A60(Unit_140254A60*,int); // 0x140254A60
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x140250EA0
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t;}
__forceinline int ListStat(unsigned char v,Entry_140254A60*list,int id){auto row=sub_00000001400F94C0(v,id);if(!row)return 0;return BaseStat(reinterpret_cast<StatList*>(list),id<<16,reinterpret_cast<StatRecord*>(row));}
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
void sub_00000001400E2380(Unit*,int,int,int,int,int,int); // 0x1400E2380
// Actual seven-input overlay API independently verified in matched1FFA40, replacing classic eighth unused slot.
void sub_000000014010F530(int,void*,void*,void*,bool); // 0x14010F530
// Complete primary SkillDesc.cpp4434 TargetPrgOverlay +actual stat-query helper chain from exact200DF0.
// 0x140202580
int sub_0000000140202580(Unit*u,int id,int level){auto version=Version(u);auto row=sub_000000014006CD90(version,id);if(!row)return 0;auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target)return 0;int overlay,sound;Entry_140254A60*list;if((row->flags&4)&&row->auraState>=0&&row->auraState<GetTables(version)->statesCount&&row->auraStat>=0&&row->auraStat<GetTables(version)->statsCount&&(list=sub_0000000140254A60(reinterpret_cast<Unit_140254A60*>(u),row->auraState))!=nullptr){int value=ListStat(version,list,row->auraStat);int bonus=((value>1?value:1)<3?(value>1?value:1):3)-1;overlay=row->overlay+bonus;sound=row->sound+bonus;}else{overlay=row->overlay;sound=row->sound;}sub_00000001400E2380(target,overlay,2,0,0,0,0);sub_000000014010F530(sound,u,nullptr,nullptr,false);return 1;}

```
