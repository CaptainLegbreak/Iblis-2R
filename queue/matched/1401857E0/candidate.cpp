struct StatList;
struct Object_1401B5340{unsigned type;unsigned pad4;unsigned id;char rest[0x1B1];unsigned char tableIndex;};
StatList* sub_000000014020D7D0(int,unsigned,unsigned,unsigned); // 0x000000014020D7D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_000000014020DFF0(Object_1401B5340*,StatList*,int); // 0x000000014020DFF0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
void sub_0000000140238EB0(Object_1401B5340*,const void*,int); // 0x0000000140238EB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
inline unsigned Id(Object_1401B5340* u){if(!u)return~0u;return u->id;}inline unsigned Type(Object_1401B5340* u){if(!u)return 6;return u->type;}inline unsigned char Version(Object_1401B5340* u){if(!u)return 0;return u->tableIndex;}
// 0x00000001401857E0
void sub_00000001401857E0(Object_1401B5340* unit,int value){auto list=sub_000000014020D7D0(4,0,Type(unit),Id(unit));if(list){auto version=Version(unit);sub_000000014020DFF0(unit,list,1);STATLIST_SetStatValue(version,list,0x44,value,0);sub_0000000140238EB0(unit,"",0);}}

