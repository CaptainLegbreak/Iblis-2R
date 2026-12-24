// Full PlrSkills238 StateStoreOwner, validated StateSet table4. APIs remain opaque.
struct Unit{char p0[0x1BD];unsigned char version;};
struct StatList;
struct Record_1400DD5D0;
struct StatRecord;
StatList* sub_000000014020EC20(Unit*,int); // 0x14020EC20
// iblis: differs full StatsEx state-list source proves Entry is the same stat-list object; Unit is the same nullable physical unit with dataset1BD. Pointer aliases only; both formals retained.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x14020BB00
void sub_0000000140239F90(Unit*,int,unsigned); // 0x140239F90
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Value(unsigned char v,StatList*list,int stat,unsigned short layer){auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;if(!list)return 0;return BaseStat(list,(stat<<16)|layer,reinterpret_cast<StatRecord*>(r));}
// 0x140189D90
void sub_0000000140189D90(Unit*u,int state){auto list=sub_000000014020EC20(u,state);if(list){auto version=Version(u);unsigned type=Value(version,list,353,0);if(type<6)sub_0000000140239F90(u,type,Value(version,list,354,0));}}

