// Full PlrSkills356 TieredOverlays/169 GetOverlay/174 ThirdsTier/185 OverlayVariants.
struct Unit{char p0[0x1BD];unsigned char version;};
struct StatList;struct Record_1400F94C0;struct StatRecord;
struct States{short unknown,overlay[4],cast;};
struct Record_14006CE00{char p0[0xA8];int count;};
States* sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
// iblis: differs actual source-proven States44 prefix exposes four overlays2..8 andcastA; same record pointer.
StatList* sub_0000000140254A60(Unit*,int); // 0x140254A60
// iblis: differs actual nullable Unit and StatsEx stat-list aliases, unchanged two physical inputs.
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int BaseStat(StatList*,int,StatRecord*); // 0x140250EA0
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x140254220
void sub_00000001401CC510(Unit*,int); // 0x1401CC510
void sub_00000001400E2380(Unit*,int,int,int,int,int,int); // 0x1400E2380
// iblis: differs actual modern seven-slot overlay API from independently exact full callers; old eighth removed, allseven retained.
void sub_00000001400E28D0(Unit*,int,int); // 0x1400E28D0
Record_14006CE00* sub_000000014006CE00(unsigned char,int); // 0x14006CE00
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int Value(unsigned char v,StatList*list,int stat){auto r=sub_00000001400F94C0(v,stat);if(!r)return 0;if(!list)return 0;return BaseStat(list,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline int OverlayId(short id){return id>=0?id:-1;}
inline int Thirds(int value,int total){int third=total/3;int two=2*third;int tier=3;if(value<third)tier=2;if(value<two)--tier;return tier;}
inline void Variants(Unit*u,int overlay){if(overlay==-1)return;auto row=sub_000000014006CE00(Version(u),overlay);int count=row?row->count:0;for(int i=0;i<count;++i)sub_00000001400E28D0(u,0,overlay+i);}
// 0x1401CC8D0
void sub_00000001401CC8D0(Unit*u,int state){auto version=Version(u);auto row=sub_00000001401B75D0(version,state);if(!row)return;auto list=sub_0000000140254A60(u,state);if(!list)return;int value=Value(version,list,132),total=Value(version,list,133);int cast=OverlayId(row->cast),one=OverlayId(row->overlay[0]),two=OverlayId(row->overlay[1]),three=OverlayId(row->overlay[2]),four=OverlayId(row->overlay[3]);int old=Value(version,list,355);int tier=Thirds(value,total);STATLIST_SetStatValue(version,list,355,tier,0);if(tier>old){sub_00000001401CC510(u,state);if(three!=-1&&tier>=3)sub_00000001400E2380(u,three,7,0,0,0,0);if(four!=-1&&tier>=2)sub_00000001400E2380(u,four,7,0,0,0,0);if(cast!=-1&&one!=-1&&two!=-1)sub_00000001400E2380(u,cast,4,0,one,two,0);}else if(tier<old){for(int i=tier;i<old;++i){Variants(u,one);Variants(u,two);}}}
