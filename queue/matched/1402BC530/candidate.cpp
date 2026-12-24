struct Unit305120 {char p0[0x1E4];unsigned low,high;};
void sub_00000001402AC5D0(unsigned char,Unit305120*,int); // 0x00000001402AC5D0
inline unsigned Roll(Unit305120* u){auto v=(unsigned long long)u->low*0x6AC690C5+u->high;u->low=(unsigned)v;u->high=(unsigned)(v>>32);return(unsigned)v;}
// 0x00000001402BC530
void sub_00000001402BC530(unsigned char version,Unit305120* unit,int skill,int extra){
 if(Roll(unit)&3){sub_00000001402AC5D0(version,unit,skill);if(extra && (Roll(unit)&1))sub_00000001402AC5D0(version,unit,49);}
 else {sub_00000001402AC5D0(version,unit,skill);sub_00000001402AC5D0(version,unit,skill);}
}
