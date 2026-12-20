// Full PlrSkills238 StateStoreOwner, validated StateSet table4. APIs remain opaque.
struct Unit{char p0[0x1BD];unsigned char version;};
struct StatList;
struct Record_1400F94C0;
struct StatRecord;
StatList* sub_0000000140254A60(Unit*,int); // 0x140254A60
// iblis: differs full StatsEx state-list source proves Entry is the same stat-list object; Unit is the same nullable physical unit with dataset1BD. Pointer aliases only; both formals retained.
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x140250EA0
void sub_0000000140280F30(Unit*,int,unsigned); // 0x140280F30
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Value(unsigned char v,StatList*list,int stat,unsigned short layer){auto r=sub_00000001400F94C0(v,stat);if(!r)return 0;if(!list)return 0;return BaseStat(list,(stat<<16)|layer,reinterpret_cast<StatRecord*>(r));}
// 0x1401CC270
void sub_00000001401CC270(Unit*u,int state){auto list=sub_0000000140254A60(u,state);if(list){auto version=Version(u);unsigned type=Value(version,list,353,0);if(type<6)sub_0000000140280F30(u,type,Value(version,list,354,0));}}

