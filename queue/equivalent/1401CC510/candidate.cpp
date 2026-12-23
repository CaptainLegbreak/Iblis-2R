// Full PlrSkills316 StateOverlays +169 GetOverlay +185 OverlayVariants, independently bound by exact StateSet6.
struct Unit{char p0[0x1BD];unsigned char version;};
struct States{short unknown,overlay[4],cast;};
struct Record_14006CE00{char p0[0xA8];unsigned count;};
States* sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
// iblis: differs actual States44 prefix exposes overlays2..8/castA; same record identity/physicalpointer.
Record_14006CE00* sub_000000014006CE00(unsigned char,int); // 0x14006CE00
void sub_00000001400E28D0(Unit*,int,int); // 0x1400E28D0
inline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
inline int OverlayId(short id){return id>=0?id:-1;}
// Literal complete OverlayTbls123 unsigned Get1OfN source helper.
inline unsigned Count(unsigned char v,int overlay){auto row=sub_000000014006CE00(v,overlay);if(!row)return 0;return row->count;}
inline void Variants(Unit*u,int overlay){if(overlay==-1)return;int count=Count(Version(u),overlay);for(int i=0;i<count;++i)sub_00000001400E28D0(u,0,overlay+i);}
// 0x1401CC510
void sub_00000001401CC510(Unit*u,int state){auto row=sub_00000001401B75D0(Version(u),state);if(!row)return;int cast=OverlayId(row->cast),one=OverlayId(row->overlay[0]),two=OverlayId(row->overlay[1]),three=OverlayId(row->overlay[2]),four=OverlayId(row->overlay[3]);if(cast!=-1){Variants(u,cast);Variants(u,cast);Variants(u,cast);}if(one!=-1){Variants(u,one);Variants(u,one);Variants(u,one);}if(two!=-1){Variants(u,two);Variants(u,two);Variants(u,two);}if(three!=-1)Variants(u,three);if(four!=-1)Variants(u,four);}

