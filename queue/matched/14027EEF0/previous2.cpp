// Non-original minimal unit/difficulty record fields; unsigned ratio preserves actual DIV instruction.
struct StatList;struct Unit{int type;char p4[4];unsigned id;char pC[0x1b1];unsigned char version;};struct Record_140078690{char p[0x3c];unsigned char denominator,numerator;char tail[0x96];};
StatList* sub_0000000140253420(int,int,int,unsigned); // 0x0000000140253420
// iblis: differs unsigned unit GUID owner slot, completecallee stores unchanged R9D; older callers use signed -1 sentinel.
Record_140078690* sub_0000000140078690(unsigned char,int); // 0x0000000140078690
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
struct D2UnitStrc;
struct D2StatListStrc;
void sub_0000000140253E30(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset); // 0x0000000140253E30
// 0x000000014027EEF0
void sub_000000014027EEF0(Unit* unit,int id){StatList* list;unsigned char version;if(unit){auto local1 = unit->type;
list=sub_0000000140253420(4,0,local1,unit->id);version=unit->version;}else{list=sub_0000000140253420(4,0,6,~0U);version=0;}auto record=sub_0000000140078690(version,id);unsigned denominator=record->denominator;if(denominator){unsigned value=(unsigned)record->numerator*100/denominator;unsigned char currentVersion;if(!unit)currentVersion=0;else currentVersion=unit->version;STATLIST_SetStatValue(currentVersion,list,67,(int)value-100,0);sub_0000000140253E30((D2UnitStrc*)unit,(D2StatListStrc*)list,1);}}

