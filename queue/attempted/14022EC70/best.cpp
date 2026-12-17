// Non-original minimal mod/unit/stat views; protected callees are declared only, with their actual observed call ABI.
struct StatList;struct Unit{char p[0x88];StatList* stats;char p90[0x12d];unsigned char version;};struct Record_1400F94C0{char p[0x14];unsigned char shift;char tail[0x12f];};struct StatRecord;struct Mod{char p[0x14];unsigned char shift;char p15[0x3b];unsigned char type,scale;unsigned short stat;};
extern int g_0000000141EBE5EC; // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0; // 0x0000000141D67CD0
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x0000000140250F10
void sub_000000014022FFB0(Unit*,Mod*,int,int,unsigned char,void*,int); // 0x000000014022FFB0
inline unsigned char Version(){unsigned char version;if(sub_0000000140073B10(g_0000000141EBE5EC)){auto unit=sub_0000000140073B10(g_0000000141EBE5EC);if(!unit)version=0;else version=unit->version;}else version=g_0000000141D67CD0;return version;}
__forceinline int Stat(Unit* unit,int id){if(!unit)return 0;auto list=unit->stats;if(!list)return 0;auto record=sub_00000001400F94C0(unit->version,id);if(!record)return 0;return sub_0000000140250F10(list,id<<16,(StatRecord*)record);}
// 0x000000014022EC70
void sub_000000014022EC70(Mod* mod,int value,void* output,int extra){auto version=Version();if((unsigned char)(mod->type-2)<=3){auto record=sub_00000001400F94C0(version,mod->stat);if(record){int id=mod->stat;int stat=Stat(sub_0000000140073B10(g_0000000141EBE5EC),id);value*=stat>>record->shift;value>>=mod->scale;}}value>>=mod->shift;sub_000000014022FFB0(sub_0000000140073B10(g_0000000141EBE5EC),mod,value,extra,0,output,4);}

