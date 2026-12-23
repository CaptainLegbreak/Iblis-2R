struct StatList;
struct Object_1402019A0{unsigned type;unsigned pad4;unsigned id;char rest[0x1B1];unsigned char tableIndex;};
StatList* sub_0000000140253420(int,unsigned,unsigned,unsigned); // 0x0000000140253420
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140253E30(Object_1402019A0*,StatList*,int); // 0x0000000140253E30
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void sub_000000014027FE50(Object_1402019A0*,const void*,int); // 0x000000014027FE50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
inline unsigned Id(Object_1402019A0* u){if(!u)return~0u;return u->id;}inline unsigned Type(Object_1402019A0* u){if(!u)return 6;return u->type;}inline unsigned char Version(Object_1402019A0* u){if(!u)return 0;return u->tableIndex;}
// 0x00000001401BCBA0
void sub_00000001401BCBA0(Object_1402019A0* unit,int value){auto list=sub_0000000140253420(4,0,Type(unit),Id(unit));if(list){auto version=Version(unit);sub_0000000140253E30(unit,list,1);STATLIST_SetStatValue(version,list,0x44,value,0);sub_000000014027FE50(unit,"",0);}}

