// Full UnitSnd308..344 GetMonSoundsRecord + MonsterTbls2478/2489 lookups.
#include "D2Assert.h"
using U64=unsigned long long;
struct MonsterData{char p0[26];unsigned char typeFlags;char p1B[15];short boss;};
struct Unit{int type,classId;char p8[8];MonsterData*data;char p18[421];unsigned char version;};
struct Sound{char bytes[0x94];};
struct Monster{char p0[0x48];short sound,uniqueSound;char tail[0x1B0];};
struct SuperUnique{char p0[20];int sound;char tail[28];};
struct Tables{char p0[0xF90];Monster*monsters;U64 monsterCount;char pFA0[16];Sound*sounds;U64 soundCount;};
struct Slot{Tables*table;void*other;};
extern Slot g_aDataTables[]; // 0x141D259C0
int sub_000000014011B9D0(Unit*); // 0x14011B9D0
// Source-positive ordinary sound-class selection: complete UnitSnd240; unchanged opaque.
SuperUnique* sub_000000014026CC70(unsigned char,int); // 0x14026CC70
Monster* sub_00000001400670E0(unsigned char,int); // 0x1400670E0
Sound* sub_000000014026ED70(unsigned char,int); // 0x14026ED70
// Complete known MonsterTbls sound-ID getter + current caller proves added dataset byte; opaque unchanged.
inline Tables* Data(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
// Actual complete MonUnique144/195 nullable type->data->normalized flag hierarchy.
inline int Type(Unit*u){if(u)return u->type;return 6;}
inline MonsterData* DataFor(Unit*u){if(Type(u)==1)return u->data;return 0;}
inline int HasFlag(Unit*u,unsigned short flag){auto d=DataFor(u);if(!d)return 0;return static_cast<unsigned short>(d->typeFlags&flag)!=0;}
inline int IsSuper(Unit*u){if(u&&u->type==1)return HasFlag(u,2);return 0;}
inline int IsUnique(Unit*u){if(u&&u->type==1)return HasFlag(u,8);return 0;}
inline int IsMinion(Unit*u){if(u&&u->type==1)return HasFlag(u,16);return 0;}
inline short Boss(Unit*u){auto d=DataFor(u);if(!d)return -1;return d->boss;}
inline Sound* SoundAt(Tables*t,int id){if(id>=0&&U64(id)<t->soundCount)return &t->sounds[id];return 0;}
inline Sound* MonsterSound(Tables*t,int id){if(U64(static_cast<__int64>(id))>=t->monsterCount)return 0;int sound=t->monsters[id].sound;return SoundAt(t,sound);}
// 0x14011BB00
Sound* sub_000000014011BB00(Unit*u){
D2_ASSERT(u);unsigned char version=u->version;int id=sub_000000014011B9D0(u);Tables*t=Data(version);
if(id>=static_cast<int>(t->monsterCount))return SoundAt(t,0);
if(u->type!=1)return MonsterSound(t,id);
if(IsSuper(u)){int boss=Boss(u);auto record=sub_000000014026CC70(version,boss);if(record&&record->sound>0)return sub_000000014026ED70(version,record->sound);}
if(IsUnique(u)||IsMinion(u)){auto record=sub_00000001400670E0(version,static_cast<short>(id));if(!record)return SoundAt(g_aDataTables[version].table,0);if(record->uniqueSound>0)return SoundAt(g_aDataTables[version].table,record->uniqueSound);}
return MonsterSound(g_aDataTables[version].table,id);
}
