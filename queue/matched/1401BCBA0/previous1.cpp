struct StatList;
struct Unit{unsigned type;unsigned pad4;unsigned id;char rest[0x1B1];unsigned char tableIndex;};
StatList* sub_0000000140253420(int,unsigned,unsigned,unsigned); // 0x0000000140253420
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140253E30(Unit*,StatList*,int); // 0x0000000140253E30
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int sub_0000000140254220(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void sub_000000014027FE50(Unit*,const void*,int); // 0x000000014027FE50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
inline unsigned Id(Unit* u){if(!u)return~0u;return u->id;}inline unsigned Type(Unit* u){if(!u)return 6;return u->type;}inline unsigned char Version(Unit* u){if(!u)return 0;return u->tableIndex;}
// 0x00000001401BCBA0
void sub_00000001401BCBA0(Unit* unit,int value){auto list=sub_0000000140253420(4,0,Type(unit),Id(unit));if(list){auto version=Version(unit);sub_0000000140253E30(unit,list,1);sub_0000000140254220(version,list,0x44,value,0);sub_000000014027FE50(unit,g_00000001415F6C40,0);}}

