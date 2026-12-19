// From Iblis-Codex MONSTERUNIQUE_AddLifePercent, 1.14d005A0D20; native95032 stat getter/setter ABI.
struct Unit;
int sub_0000000140256210(Unit*); // 0x0000000140256210
void sub_0000000140254410(Unit*,int,int,int); // 0x0000000140254410
// 0x00000001403D4E70
void sub_00000001403D4E70(Unit* p,int percentage){int hp=sub_0000000140256210(p);int bonus;if(hp>0x100000){if(100>(hp>>4))bonus=(int)(hp*(long long)percentage/100);else bonus=percentage*(hp/100);}else if(percentage>0x10000){if(100>(percentage>>4))bonus=(int)(hp*(long long)percentage/100);else bonus=hp*(percentage/100);}else bonus=percentage*hp/100;hp+=bonus;sub_0000000140254410(p,7,hp,0);sub_0000000140254410(p,6,hp,0);}

