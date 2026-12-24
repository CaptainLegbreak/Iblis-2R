// Non-original minimal unit/difficulty record fields; unsigned ratio preserves actual DIV instruction.
struct StatList;struct Unit{int type;char p4[4];unsigned id;char pC[0x1b1];unsigned char version;};struct Record_14006E750{char p[0x3c];unsigned char denominator,numerator;char tail[0x96];};
StatList* sub_000000014020D7D0(int,int,int,unsigned); // 0x000000014020D7D0
// iblis: differs unsigned unit GUID owner slot, completecallee stores unchanged R9D; older callers use signed -1 sentinel.
Record_14006E750* sub_000000014006E750(unsigned char,int); // 0x000000014006E750
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
struct D2UnitStrc;
struct D2StatListStrc;
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset); // 0x000000014020DFF0
// 0x0000000140237F50
void sub_0000000140237F50(Unit* unit,int id){StatList* list;unsigned char version;if(unit){auto local1 = unit->type;
list=sub_000000014020D7D0(4,0,local1,unit->id);version=unit->version;}else{list=sub_000000014020D7D0(4,0,6,~0U);version=0;}auto record=sub_000000014006E750(version,id);unsigned denominator=record->denominator;if(denominator){unsigned value=(unsigned)record->numerator*100/denominator;unsigned char currentVersion;if(!unit)currentVersion=0;else currentVersion=unit->version;STATLIST_SetStatValue(currentVersion,list,67,(int)value-100,0);Merge((D2UnitStrc*)unit,(D2StatListStrc*)list,1);}}

