// Full primary SUnitDmg.cpp1683 SUNITDMG_ExecuteEvents, corroborated by many exact SkillItem callbacks.
// Modern local poison-state dispatch and damage fields are labelled physical adaptation; all external APIs remain opaque.
struct StatList;struct StatRecord;struct Record_1400F94C0;
struct D2UnitStrc{int type,classId,id,mode;char gap10[0x78];StatList*stats;char gap90[0x60];int lastType,lastId;char gapF8[0x2C];unsigned flags,flagsEx;char gap12C[0x91];unsigned char version;};
struct D2GameStrc{char gap[0x106];unsigned char version;char gap107[0x69];int frame;};
struct D2DamageStrc{unsigned dwHitFlags;unsigned short wResultFlags,extra;char gap8[0x10];int nTickCount;char gap1C[8];int burn,burnLen;char gap2C[0xC];int poison,poisonLen;char gap40[0xD8];int cold,freeze;char gap120[4];int mana,stamina,stun,absLife,total;};
struct Record_14006CAE0{char gap[0x3D];unsigned char flags;};
struct Record_1401B75D0{char gap[0x3C];unsigned char poisonDispatch;};
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
Record_1401B75D0*sub_00000001401B75D0(unsigned char,int); // 0x1401B75D0
Record_1400F94C0*sub_00000001400F94C0(unsigned char,int); // 0x1400F94C0
int sub_0000000140250F10(StatList*,int,StatRecord*); // 0x140250F10
void SetStat(D2UnitStrc*,int,int,unsigned short); // 0x140254410
int AreHostile(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x140379910
void CalculateTotal(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x1403972F0
int Trigger(void*,int,void*,void*,void*); // 0x14039E230
void ApplyLeech(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x140398050
void UMod(void*,D2UnitStrc*,void*,int,int,int); // 0x1403DB810
int AddLife(D2UnitStrc*,int); // 0x140392FF0
void ApplyStun(D2UnitStrc*,D2UnitStrc*,int); // 0x140393180
void ApplyCold(D2UnitStrc*,D2UnitStrc*,int); // 0x140394230
void ApplyFreeze(D2UnitStrc*,D2UnitStrc*,int); // 0x1403949C0
void ModernPoison(D2UnitStrc*,D2UnitStrc*,D2DamageStrc*); // 0x140393B80
void ApplyPoison(D2GameStrc*,int,int,D2UnitStrc*,int,int,int,int,int); // 0x140393770
void ApplyBurn(D2UnitStrc*,D2UnitStrc*,int,int); // 0x140393EB0
bool sub_00000001403367C0(void*,void*,int,unsigned); // 0x1403367C0
void RemoveOnHit(D2UnitStrc*); // 0x14044D690
inline int Stat(D2UnitStrc*u,int id){if(!u)return 0;auto s=u->stats;if(!s)return 0;auto r=sub_00000001400F94C0(u->version,id);if(!r)return 0;return sub_0000000140250F10(s,id<<16,reinterpret_cast<StatRecord*>(r));}
inline unsigned MonFlag(Record_14006CAE0*r){return r->flags&0x80;}
inline int Type(D2UnitStrc*u){if(!u)return 6;return u->type;}
inline int Dead(D2UnitStrc*u){if(u->flags&0x10000)return true;switch(u->type){case 0:return !u->mode||u->mode==17;case 1:return !u->mode||u->mode==12;default:return u->flagsEx&0x4000000;}}
inline void StoreLast(D2UnitStrc*u,D2UnitStrc*a){if(a){u->lastType=a->type;u->lastId=a->id;u->flagsEx|=0x20000;}else{u->flagsEx&=~0x20000u;u->lastType=0;u->lastId=0;}}
// Real inlined DrainLife/Mana/Stamina bodies from primary469/535/553, modern same stat ids and fixed256 threshold.
inline void DrainLife(D2UnitStrc*u,int amount){if(amount>0){int value=Stat(u,6)-amount;if(value<256)value=0;SetStat(u,6,value,0);}}
inline int DrainMana(D2UnitStrc*u,int amount){if(amount<=0)return 0;int value=Stat(u,8)-amount;if(value<256)value=0;SetStat(u,8,value,0);return value?amount:0;}
inline int DrainStamina(D2UnitStrc*u,int amount){if(amount<=0)return 0;int value=Stat(u,10)-amount;if(value<0||value<256)value=0;SetStat(u,10,value,0);return value?amount:0;}
// 0x140398940
void SUNITDMG_ExecuteEvents(D2GameStrc*g,D2UnitStrc*a,D2UnitStrc*d,int missile,D2DamageStrc*p){
 if(!AreHostile(g,a,d)&&!(p->dwHitFlags&0x1000)){p->wResultFlags&=(unsigned short)~3;return;}
 // Current retail removed classic room/town filter here.
 int aType=Type(a);int dType;if(!d)return;dType=d->type;if(dType==1){auto row=sub_000000014006CAE0(g->version,d->classId);if(!row||!MonFlag(row))return;}if(Dead(d))return;StoreLast(d,a);
 if(missile)CalculateTotal(g,a,d,p);
 if(!(p->wResultFlags&0x20)&&(p->wResultFlags&1)){if(missile){if(p->dwHitFlags&0x20){if(!(p->dwHitFlags&0x80))Trigger(g,6,a,d,p);Trigger(g,2,d,a,p);}}else{Trigger(g,5,a,d,p);Trigger(g,1,d,a,p);}}
 ApplyLeech(g,a,d,p);if(aType==1&&(p->wResultFlags&1))UMod(g,a,nullptr,3,0,0);AddLife(d,p->absLife);DrainLife(d,p->total);DrainMana(d,p->mana);DrainStamina(d,p->stamina);ApplyStun(a,d,p->stun);ApplyCold(a,d,p->cold);ApplyFreeze(a,d,p->freeze);
 auto poisonState=sub_00000001401B75D0(g->version,2);if(poisonState&&poisonState->poisonDispatch)ModernPoison(a,d,p);else{int type=6,id=-1;if(a){type=a->type;id=a->id;}ApplyPoison(g,id,type,d,p->poison,p->poisonLen,-1,-1,-1);}ApplyBurn(a,d,p->burn,p->burnLen);
 if(Stat(d,6)>0&&!(p->wResultFlags&0x400)){p->wResultFlags&=(unsigned short)~2;if(p->total&&dType==1){if(Stat(d,74))sub_00000001403367C0(g,d,3,g->frame+1);RemoveOnHit(d);}}else p->wResultFlags|=2;
 if(!(p->wResultFlags&0x20)&&(p->wResultFlags&2)){Trigger(g,10,d,a,p);Trigger(g,9,a,d,p);}
}
