// Full Common/UNITS/Missile.cpp546 AddElements + actual current mastery additions.
// Real named damage fields plus observed poison byte44/scale48; parent and matched Scale independently prove extent84.
struct Damage{int flags,min,max,fireMin,fireMax,fireLength,lightMin,lightMax,magicMin,magicMax,coldMin,coldMax,coldLength,poisonMin,poisonMax,poisonLength,poisonCount;unsigned char poisonState;int scale,lifeMin,lifeMax,manaMin,manaMax,staminaMin,staminaMax,stunLength,burnMin,burnMax,burnLength,demonPercent,undeadPercent,targetAC,damagePercent;};
static_assert(sizeof(Damage)==0x84,"current damage extent");
struct StatList;
struct Unit{char prefix[0x88];StatList*stats;char gap90[0x12D];unsigned char version;};
struct StatRecord;
struct StateRow{char prefix[0x3C];unsigned char poisonMetadata;};
StatRecord* StatRow(unsigned char,int); // 0x1400F94C0
StateRow* State(unsigned char,int); // 0x1401B75D0
int Total(StatList*,int,StatRecord*); // 0x140250F10
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline int Stat(Unit*u,int id){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto r=StatRow(Version(u),id);if(!r)return 0;return Total(list,id<<16,r);}
// Literal complete primary MissMode.cpp3597 / Units.cpp3806 ratio helper; all branches retained.
__forceinline int Ratio(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor<=(value>>4))return multiplier*(value/divisor);return(int)(value*(long long)multiplier/divisor);}if(multiplier>0x10000){if(divisor>(multiplier>>4))return(int)(value*(long long)multiplier/divisor);return value*(multiplier/divisor);}return multiplier*value/divisor;}
// 0x1402D8E80
void sub_00000001402D8E80(Damage*d,Unit*u,int shift){
 d->fireMin+=Stat(u,48)<<shift;d->fireMax+=Stat(u,49)<<shift;
 d->lightMin+=Stat(u,50)<<shift;d->lightMax+=Stat(u,51)<<shift;
 d->magicMin+=Stat(u,52)<<shift;d->magicMax+=Stat(u,53)<<shift;
 d->coldMin+=Stat(u,54)<<shift;d->coldMax+=Stat(u,55)<<shift;d->coldLength+=Stat(u,56);
 auto poison=State(Version(u),2);d->poisonState=poison?poison->poisonMetadata:0;
 d->poisonMin+=Stat(u,57);d->poisonMax+=Stat(u,58);int length=Stat(u,101);
 if(length>0)d->poisonLength+=length;else{d->poisonLength+=Stat(u,59);d->poisonCount+=Stat(u,326);}
 d->lifeMin+=Stat(u,60);d->manaMin+=Stat(u,62);d->burnMin+=Stat(u,316);d->burnMax+=Stat(u,317);d->burnLength+=Stat(u,315);
 // Modern ordinary damage masteries follow base additions; distinct opaque reads retained for each field.
 d->fireMin+=Ratio(d->fireMin,Stat(u,329),100);d->fireMax+=Ratio(d->fireMax,Stat(u,329),100);
 d->lightMin+=Ratio(d->lightMin,Stat(u,330),100);d->lightMax+=Ratio(d->lightMax,Stat(u,330),100);
 d->magicMin+=Ratio(d->magicMin,Stat(u,357),100);d->magicMax+=Ratio(d->magicMax,Stat(u,357),100);
 d->coldMin+=Ratio(d->coldMin,Stat(u,331),100);d->coldMax+=Ratio(d->coldMax,Stat(u,331),100);
 d->poisonMin+=Ratio(d->poisonMin,Stat(u,332),100);d->poisonMax+=Ratio(d->poisonMax,Stat(u,332),100);
}

