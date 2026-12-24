// Full PlrSkills356 TieredOverlays/169 GetOverlay/174 ThirdsTier/185 OverlayVariants.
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
void sub_000000014018A030(Unit*,int); // 0x14018A030
void sub_00000001400CAD10(Unit*,int,int,int,int,int,int); // 0x1400CAD10
// iblis: differs actual modern seven-slot overlay API from independently exact full callers; old eighth removed, allseven retained.
void sub_00000001400CB260(Unit*,int,int); // 0x1400CB260
Record_140067400* sub_0000000140067400(unsigned char,int); // 0x140067400
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Value(unsigned char v,StatList*list,int stat){auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;if(!list)return 0;return BaseStat(list,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline int OverlayId(short id){return id>=0?id:-1;}
inline int Thirds(int value,int total){int third=total/3;int two=2*third;int tier=3;if(value<third)tier=2;if(value<two)--tier;return tier;}
inline void Variants(Unit*u,int overlay){if(overlay==-1)return;auto row=sub_0000000140067400(Version(u),overlay);int count=row?row->count:0;for(int i=0;i<count;++i)sub_00000001400CB260(u,0,overlay+i);}
// 0x14018A3F0
void sub_000000014018A3F0(Unit*u,int state){auto version=Version(u);auto row=sub_0000000140180910(version,state);if(!row)return;auto list=sub_000000014020EC20(u,state);if(!list)return;int value=Value(version,list,132),total=Value(version,list,133);int cast=OverlayId(row->cast),one=OverlayId(row->overlay[0]),two=OverlayId(row->overlay[1]),three=OverlayId(row->overlay[2]),four=OverlayId(row->overlay[3]);int old=Value(version,list,355);int tier=Thirds(value,total);STATLIST_SetStatValue(version,list,355,tier,0);if(tier>old){sub_000000014018A030(u,state);if(three!=-1&&tier>=3)sub_00000001400CAD10(u,three,7,0,0,0,0);if(four!=-1&&tier>=2)sub_00000001400CAD10(u,four,7,0,0,0,0);if(cast!=-1&&one!=-1&&two!=-1)sub_00000001400CAD10(u,cast,4,0,one,two,0);}else if(tier<old){for(int i=tier;i<old;++i){Variants(u,one);Variants(u,two);}}}
