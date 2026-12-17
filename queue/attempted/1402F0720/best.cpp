struct AI2F0720{int kind,target;unsigned long long p8,flags;};
struct Monster2F0720{char p0[0x40];AI2F0720* ai;};
struct Unit2F0720{char p0[0x10];Monster2F0720* monster;char p18[0x1C8];int mode;unsigned low,high;};
struct Direction2F0720{int first,second;};
extern Direction2F0720 g_0000000141730358[4]; // 0x0000000141730358
Monster2F0720* sub_00000001402F00D0(Monster2F0720*,int,int); // 0x00000001402F00D0
void sub_00000001402EFC30(Monster2F0720*); // 0x00000001402EFC30
// Non-original minimal monster/AI/seed views; signed32 direction remainder and widened table index retain the observed width transitions.
// 0x00000001402F0720
void sub_00000001402F0720(Unit2F0720* unit){auto monster=unit->monster;auto seed=(unsigned long long)unit->low*0x6AC690C5+unit->high;unit->low=(unsigned)seed;unit->high=(unsigned)(seed>>32);long long direction=seed&3;for(long long n=3;n;--n){auto other=sub_00000001402F00D0(monster,(int)direction,1);if(other){sub_00000001402EFC30(monster);sub_00000001402EFC30(other);}direction=((int)direction+1)%4;}int kind;switch(unit->mode){case 17:kind=g_0000000141730358[direction].first;break;case 34:kind=g_0000000141730358[direction].second;break;default:return;}auto ai=monster->ai;ai->flags|=2;ai->target=-1;ai->kind=kind;}

