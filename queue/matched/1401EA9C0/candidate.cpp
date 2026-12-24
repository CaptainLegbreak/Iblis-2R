// Non-original minimal mod/unit/stat views; protected callees are declared only, with their actual observed call ABI.
struct StatList;struct Unit{char p[0x88];StatList* stats;char p90[0x12d];unsigned char version;};struct Record_1400DD5D0{char p[0x14];unsigned char shift;char tail[0x12f];};struct StatRecord;struct Mod{char p[0x14];unsigned char shift;char p15[0x3b];unsigned char type,scale;unsigned short stat;};
extern int g_PlayerIndex; // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF; // 0x0000000141C78ABF
Unit* sub_000000014006B290(int); // 0x000000014006B290
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int sub_000000014020BB70(StatList*,int,StatRecord*); // 0x000000014020BB70
void sub_00000001401EBA60(Unit*,Mod*,int,int,unsigned char,void*,int); // 0x00000001401EBA60
inline unsigned char UnitVersion(Unit* unit){if(!unit)return 0;return unit->version;}inline unsigned char Version(){return sub_000000014006B290(g_PlayerIndex)?UnitVersion(sub_000000014006B290(g_PlayerIndex)):g_0000000141C78ABF;}
__forceinline int Stat(Unit* unit,int id){if(!unit)return 0;auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400DD5D0(unit->version,id);if(!record)return 0;return sub_000000014020BB70(list,id<<16,(StatRecord*)record);}
// 0x00000001401EA9C0
void sub_00000001401EA9C0(Mod* mod,int value,void* output,int extra){auto version=Version();if((unsigned char)(mod->type-2)<=3){auto record=sub_00000001400DD5D0(version,mod->stat);if(record){int id=mod->stat;int stat=Stat(sub_000000014006B290(g_PlayerIndex),id);value*=stat>>record->shift;value>>=mod->scale;}}value>>=mod->shift;sub_00000001401EBA60(sub_000000014006B290(g_PlayerIndex),mod,value,extra,0,output,4);}

