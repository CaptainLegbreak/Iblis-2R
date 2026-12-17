using U64=unsigned long long;
struct Channel{unsigned char value;char unobserved[7];};
extern Channel g_0000000141EC16B4[2304]; // 0x141EC16B4
extern Channel g_0000000141EC16B5[2304]; // 0x141EC16B5
extern Channel g_0000000141EC16B6[2304]; // 0x141EC16B6
extern Channel g_0000000141EC16B7[2304]; // 0x141EC16B7
extern unsigned g_0000000141EC5EC0[256]; // 0x141EC5EC0
extern int g_0000000141ECA2C0; // 0x141ECA2C0
extern int g_0000000141ECA2C4; // 0x141ECA2C4
inline unsigned char Blend(unsigned old,unsigned oldWeight,unsigned color,unsigned weight,unsigned inverse){unsigned result=((old*oldWeight+color*weight)*inverse)>>16;if(result>255)result=255;return(unsigned char)result;}
// non-original interleaved channel-symbol views bind the four observed active bytes with actual8B stride; their unobserved tails are never accessed.
// non-original explicit unsigned32 arithmetic preserves all observed multiply/add wrap and unsigned clamps; coordinates retain arithmetic shifts and unsigned bounds.
// 0x140098A90
void sub_0000000140098A90(int x,int y,unsigned weight,unsigned char red,unsigned char green,unsigned char blue){int cx=(int)((unsigned)(x>>3)-(unsigned)g_0000000141ECA2C0);if((unsigned)cx>=48)return;int cy=(int)((unsigned)(y>>3)-(unsigned)g_0000000141ECA2C4);if((unsigned)cy>=48)return;auto index=(long long)cy*48+cx;unsigned oldA=g_0000000141EC16B4[index].value,oldR=g_0000000141EC16B5[index].value,oldG=g_0000000141EC16B6[index].value,oldB=g_0000000141EC16B7[index].value;unsigned alpha=255,sum=oldA+weight;if(sum<alpha)alpha=sum;g_0000000141EC16B4[index].value=(unsigned char)alpha;unsigned inverse=g_0000000141EC5EC0[alpha];g_0000000141EC16B5[index].value=Blend(oldR,oldA,red,weight,inverse);g_0000000141EC16B6[index].value=Blend(oldG,oldA,green,weight,inverse);g_0000000141EC16B7[index].value=Blend(oldB,oldA,blue,weight,inverse);}
