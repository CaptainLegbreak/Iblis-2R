// From Iblis-Codex MONSTERUNIQUE_AddLifePercent, 1.14d005A0D20; native95032 stat getter/setter ABI.
struct Unit;
int STATLIST_GetMaxLifeFromUnit(Unit*); // 0x000000014020FA50
void SetStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0
// 0x00000001403D8530
void sub_00000001403D8530(Unit* p,int percentage){int hp=STATLIST_GetMaxLifeFromUnit(p);int bonus;if(hp>0x100000){if(100>(hp>>4))bonus=(int)(hp*(long long)percentage/100);else bonus=percentage*(hp/100);}else if(percentage>0x10000){if(100>(percentage>>4))bonus=(int)(hp*(long long)percentage/100);else bonus=hp*(percentage/100);}else bonus=percentage*hp/100;hp+=bonus;SetStat(p, 7, hp, 0);SetStat(p, 6, hp, 0);}

