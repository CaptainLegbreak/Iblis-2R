// Non-original minimal unit prefix; actual shared stat setter and packet sender declarations retained.
struct Unit{int type;char p4[4];int id;char pC[0x1b1];unsigned char version;};struct StatList;
StatList* sub_000000014020D7D0(int,int,int,int); // 0x000000014020D7D0
void sub_000000014020DFF0(Unit*,StatList*,int); // 0x000000014020DFF0
int sub_000000014020E3E0(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
void sub_00000001402F1020(Unit*,unsigned short,int,Unit*,unsigned short); // 0x00000001402F1020
// 0x0000000140382790
void sub_0000000140382790(Unit* unit){unsigned id;if(unit)id=unit->id;else id=-1;int type;if(unit)type=unit->type;else type=6;auto list=sub_000000014020D7D0(0,0,type,id);if(list){sub_000000014020DFF0(unit,list,1);unsigned char version;if(!unit)version=0;else version=unit->version;sub_000000014020E3E0(version,list,79,25,0);sub_000000014020E3E0(version,list,80,25,0);sub_00000001402F1020(unit,79,25,unit,0);sub_00000001402F1020(unit,80,25,unit,0);}}


