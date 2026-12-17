// Non-original minimal unit prefix; actual shared stat setter and packet sender declarations retained.
struct Unit{int type;char p4[4];int id;char pC[0x1b1];unsigned char version;};struct StatList;
StatList* sub_0000000140253420(int,int,int,int); // 0x0000000140253420
void sub_0000000140253E30(Unit*,StatList*,int); // 0x0000000140253E30
int sub_0000000140254220(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void sub_000000014033BC50(Unit*,unsigned short,int,Unit*,unsigned short); // 0x000000014033BC50
// 0x00000001403CE3D0
void sub_00000001403CE3D0(Unit* unit){unsigned id;if(unit)id=unit->id;else id=-1;int type;if(unit)type=unit->type;else type=6;auto list=sub_0000000140253420(0,0,type,id);if(list){sub_0000000140253E30(unit,list,1);unsigned char version;if(!unit)version=0;else version=unit->version;sub_0000000140254220(version,list,79,25,0);sub_0000000140254220(version,list,80,25,0);sub_000000014033BC50(unit,79,25,unit,0);sub_000000014033BC50(unit,80,25,unit,0);}}


