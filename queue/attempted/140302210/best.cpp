struct Unit302210 { char p0[0x1E4];unsigned low,high; };
struct Stat302210 {int a,b,c,d;};
extern Stat302210 g_0000000141730D00[40]; // 0x0000000141730D00
void sub_00000001402F3BA0(unsigned char,Unit302210*,int,int,int,int,bool); // 0x00000001402F3BA0
// 0x0000000140302210
void sub_0000000140302210(unsigned char version,Unit302210* unit) {
 unsigned long long seed=(unsigned long long)unit->low*0x6AC690C5+unit->high;
 unit->low=(unsigned)seed;unit->high=(unsigned)(seed>>32);
 unsigned row=((unsigned)seed&7)*5;
 for(long long i=0;i<5;++i) {auto& s=g_0000000141730D00[row+i];sub_00000001402F3BA0(version,unit,s.c,s.d,s.a,s.b,false);}
}


