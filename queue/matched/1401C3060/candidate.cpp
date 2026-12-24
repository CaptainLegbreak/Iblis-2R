struct StatList;
struct Unit{char p0[0x88];StatList*stats;char p90[0x12D];unsigned char version;};
struct StatRecord;
StatRecord*StatRow(unsigned char,int); // 0x00000001400DD5D0
// iblis: differs equivalent actual ItemStatCost pointer projection.
int Total(StatList*,int,StatRecord*); // 0x000000014020BB70
// iblis: differs equivalent actual StatList/ItemStatCost aliases; full canonical three-slot API unchanged.
inline int UnitStat(Unit*unit,int stat){if(!unit)return 0;auto list=unit->stats;if(!list)return 0;auto row=StatRow(unit->version,stat);if(!row)return 0;return Total(list,stat<<16,row);}
template<class T>inline const T&Max(const T&a,const T&b){return a<b?b:a;}
// Full primary Client/UI/SkillDesc.cpp2013..2055 AddElementalStatDamage.
// Same poison-length block in supplied modern1402465C0.cpp92..97 uses actual const-reference Max(1,count). Positively identified
// independently by current complete DrawWeaponStatDamage208B70 four-input call and every case's stat roles.
// Discarded unrelated medium compiled-hint CollectCombinedStats before claim; no such algorithm copied.
// Poison divisor always clamped to>=1 before the length read, as in the primary block;
// actual modern Max produces the initialized denominator value. Known Stat APIs opaque.
// No retail assertion sites in this current target, and no classic-only checks invented.
// 0x00000001401C3060
void SKILLDESC_AddElementalStatDamage(Unit*unit,int*minimum,int*maximum,unsigned char type){
 switch(type){
 case 1:*minimum+=UnitStat(unit,48);*maximum+=UnitStat(unit,49);break;
 case 2:*minimum+=UnitStat(unit,50);*maximum+=UnitStat(unit,51);break;
 case 4:case 12:*minimum+=UnitStat(unit,54);*maximum+=UnitStat(unit,55);break;
 case 3:*minimum+=UnitStat(unit,52);*maximum+=UnitStat(unit,53);break;
 case 5:{int length=UnitStat(unit,101);if(length<=0){const int count=Max(1,UnitStat(unit,326));length=UnitStat(unit,59)/count;}int minDamage=UnitStat(unit,57);int maxDamage=UnitStat(unit,58);*minimum+=minDamage*length>>8;*maximum+=maxDamage*length>>8;break;}
 }
}
