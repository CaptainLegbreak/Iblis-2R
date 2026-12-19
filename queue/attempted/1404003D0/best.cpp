// Full ordinary missile damage callback source: Codex MissMode.cpp, anchored table14164DDA0.
struct Game{char p[0x106];unsigned char version;};
struct StatList; struct StatRecord; struct Record_1400F94C0; struct Record_1400DD730;struct Record_14006CAE0;struct Linked_14006CB50;
struct Unit{int type,classId;char p8[0x28-8];unsigned low,high;char p30[0x88-0x30];StatList*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x128-0xF0];unsigned flagsEx;char p12C[0x1BD-0x12C];unsigned char version;};
struct Damage{unsigned hitClass;unsigned short resultFlags;char p6[0x18-6];int physical;};
struct MissileRecord{char p[0x9C];int param0,param1;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x1400DD730
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
Linked_14006CB50* sub_000000014006CB50(unsigned char,int); // 0x14006CB50
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
struct D2GameStrc;struct D2UnitStrc;
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x1403772D0
int GetDamage(Game*,Unit*,Unit*,Damage*); // 0x1403F07E0
void AddDamage(Game*,Unit*,void*,Damage*,int); // 0x1403F0E40
// Non-original bounded record projections preserve actual returned record extents and bytes.
inline unsigned ClassId(Unit*u){if(!u)return~0u;return u->classId;}
inline MissileRecord* Record(Game*g,Unit*u){return reinterpret_cast<MissileRecord*>(sub_00000001400DD730(g->version,(int)ClassId(u)));}
inline bool Undead(Unit*u){if(!u||u->type!=1)return false;auto r=reinterpret_cast<unsigned char*>(sub_000000014006CAE0(u->version,u->classId));return r&&((r[0x3D]&8)||(r[0x3D]&0x10));}
inline bool Demon(Unit*u){if(!u||u->type!=1)return false;auto r=reinterpret_cast<unsigned char*>(sub_000000014006CAE0(u->version,u->classId));return r&&(r[0x3D]&0x20);}
// Non-original equivalent quotient comparison uses rounded-down multiple16, preserving the signed division decision for positive guarded operands.
inline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor*16<=(value&~15))return multiplier*(value/divisor);return(int)(value*(long long)multiplier/divisor);}if(multiplier>0x10000){if(divisor*16>(multiplier&~15))return(int)(value*(long long)multiplier/divisor);return value*(multiplier/divisor);}return multiplier*value/divisor;}
inline Unit* Owner(Game*g,Unit*u){if(!u||!(u->flagsEx&0x400))return nullptr;return reinterpret_cast<Unit*>(sub_00000001403772D0(reinterpret_cast<D2GameStrc*>(g),u->ownerType,u->ownerId));}
inline int Total(Unit*u,int stat){auto s=u->stats;if(!s)return 0;auto r=sub_00000001400F94C0(u->version,stat);if(!r)return 0;return sub_0000000140250F10(s,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline bool MonFlag(Game*g,Unit*u,int flag){auto r=reinterpret_cast<unsigned char*>(sub_000000014006CB50(g->version,u->classId));return r&&((r[4+(flag>>3)]>>(flag&7))&1);}
inline unsigned Random(Unit*u){unsigned long long seed=(unsigned long long)u->low*0x6AC690C5+u->high;u->low=(unsigned)seed;u->high=(unsigned)(seed>>32);return(unsigned)seed;}
// 0x1404003D0
void BlessedHammer(Game*g,Unit*m,Unit*u,Damage*d){auto r=Record(g,m);if(!r)return;const int damage=GetDamage(g,m,u,d);if(r->param0>0&&Undead(u))AddDamage(g,m,u,d,Ratio(damage,r->param0,100));if(r->param1>0&&Demon(u))AddDamage(g,m,u,d,Ratio(damage,r->param1,100));}
