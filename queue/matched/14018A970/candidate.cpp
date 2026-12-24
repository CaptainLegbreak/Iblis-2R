// Full PlrSkills539 TieredOverlayPairs/169 GetOverlay/174 ThirdsTier/185 OverlayVariants; source table8/current wholeflow corroborated.
struct Unit{char p0[0x1BD];unsigned char version;};
struct StatList;struct Record_1400DD5D0;struct StatRecord;
struct States{short unknown,overlay[4],cast;};
struct Record_140067400{char p0[0xA8];int count;};
States* sub_0000000140180910(unsigned char,int); // 0x140180910
// iblis: differs actual source-proven States44 prefix exposes four overlays2..8 andcastA; same record pointer.
StatList* sub_000000014020EC20(Unit*,int); // 0x14020EC20
// iblis: differs actual nullable Unit and StatsEx stat-list aliases, unchanged two physical inputs.
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char,int); // 0x1400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x14020BB00
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x14020E3E0
void sub_000000014018A720(Unit*,int); // 0x14018A720
void sub_00000001400CAD10(Unit*,int,int,int,int,int,int); // 0x1400CAD10
// iblis: differs actual modern seven-slot overlay API from independently exact full callers; old eighth removed, allseven retained.
void sub_00000001400CB260(Unit*,int,int); // 0x1400CB260
Record_140067400* sub_0000000140067400(unsigned char,int); // 0x140067400
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Value(unsigned char v,StatList*list,int stat){auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;if(!list)return 0;return BaseStat(list,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline int OverlayId(short id){return id>=0?id:-1;}
inline int Thirds(int value,int total){int third=total/3;int two=2*third;int tier=3;if(value<third)tier=2;if(value<two)--tier;return tier;}
__forceinline void Variants(Unit*u,int overlay){if(overlay==-1)return;auto row=sub_0000000140067400(Version(u),overlay);int count=row?row->count:0;for(int i=0;i<count;++i)sub_00000001400CB260(u,0,overlay+i);}
// 0x000000014018A970
void sub_000000014018A970(Unit*u,int state){auto version=Version(u);auto row=sub_0000000140180910(version,state);if(!row)return;auto list=sub_000000014020EC20(u,state);if(!list)return;
 const int value=Value(version,list,132),total=Value(version,list,133);const int one=OverlayId(row->overlay[0]),two=OverlayId(row->overlay[1]),three=OverlayId(row->overlay[2]);const int old=Value(version,list,355);const int tier=Thirds(value,total);STATLIST_SetStatValue(version,list,355,tier,0);
 if(tier>old){sub_000000014018A720(u,state);
 if(three!=-1&&tier>=3){sub_00000001400CAD10(u,three,3,0,0,0,0);sub_00000001400CAD10(u,three+1,3,0,0,0,0);}
 if(two!=-1&&tier>=2){sub_00000001400CAD10(u,two,3,0,0,0,0);sub_00000001400CAD10(u,two+1,3,0,0,0,0);}
 if(one!=-1&&tier>=1){sub_00000001400CAD10(u,one,3,0,0,0,0);sub_00000001400CAD10(u,one+1,3,0,0,0,0);}
 }else{
 if(three&&tier<=2){Variants(u,three);Variants(u,three+1);}
 if(two&&tier<=1){Variants(u,two);Variants(u,two+1);}
 if(one&&one<=1){Variants(u,one);Variants(u,one+1);}
 }}

