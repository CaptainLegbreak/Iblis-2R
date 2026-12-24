using U64=unsigned long long;
struct Channel{unsigned char value;char unobserved[7];};
extern Channel g_0000000141DD23E4[2304]; // 0x141DD23E4
extern Channel g_0000000141DD23E5[2304]; // 0x141DD23E5
extern Channel g_0000000141DD23E6[2304]; // 0x141DD23E6
extern Channel g_0000000141DD23E7[2304]; // 0x141DD23E7
extern unsigned g_0000000141DD6BE0[256]; // 0x141DD6BE0
extern int g_0000000141DDAFE0; // 0x141DDAFE0
extern int g_0000000141DDAFE4; // 0x141DDAFE4
inline unsigned char Blend(unsigned old,unsigned oldWeight,unsigned color,unsigned weight,unsigned inverse){unsigned result=((old*oldWeight+color*weight)*inverse)>>16;if(result>255)result=255;return(unsigned char)result;}
// non-original interleaved channel-symbol views bind the four observed active bytes with actual8B stride; their unobserved tails are never accessed.
// non-original explicit unsigned32 arithmetic preserves all observed multiply/add wrap and unsigned clamps; coordinates retain arithmetic shifts and unsigned bounds.
// 0x140088240
void sub_0000000140088240(int x,int y,unsigned weight,unsigned char red,unsigned char green,unsigned char blue){int cx=(int)((unsigned)(x>>3)-(unsigned)g_0000000141DDAFE0);if((unsigned)cx>=48)return;int cy=(int)((unsigned)(y>>3)-(unsigned)g_0000000141DDAFE4);if((unsigned)cy>=48)return;auto index=(long long)cy*48+cx;unsigned oldA=g_0000000141DD23E4[index].value,oldR=g_0000000141DD23E5[index].value,oldG=g_0000000141DD23E6[index].value,oldB=g_0000000141DD23E7[index].value;unsigned alpha=255,sum=oldA+weight;if(sum<alpha)alpha=sum;g_0000000141DD23E4[index].value=(unsigned char)alpha;unsigned inverse=g_0000000141DD6BE0[alpha];g_0000000141DD23E5[index].value=Blend(oldR,oldA,red,weight,inverse);g_0000000141DD23E6[index].value=Blend(oldG,oldA,green,weight,inverse);g_0000000141DD23E7[index].value=Blend(oldB,oldA,blue,weight,inverse);}
