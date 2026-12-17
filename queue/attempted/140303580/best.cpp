#include "D2Assert.h"
struct Record303580{int id,layer,relative,lower,upper;};
extern const Record303580 g_0000000141731010[3]; // 0x0000000141731010
struct Data303580{char p0[0xB0];int width,height;};
struct Unit303580{char p0[0x18];Data303580* data;char p20[0xC];int value,bound;char p34[0x1C4];int id;};
void sub_00000001402F3BA0(unsigned char,Unit303580*,int,int,int,int,bool); // 0x00000001402F3BA0
// Non-original physical record/unit prefixes; referenced1731020 is the last field of the first20-byte table row at1731010.
// 0x0000000140303580
void sub_0000000140303580(unsigned char version,Unit303580* unit){auto data=unit->data;/* Non-original signed physical cursor follows the observed upper-field anchor and signed address comparison. */ auto start=(long long)&g_0000000141731010[0].upper;for(auto cursor=start;cursor<start+(long long)sizeof(g_0000000141731010);cursor+=(long long)sizeof(Record303580)){auto p=(const Record303580*)(cursor-16);if(unit->id==p->id){int low,high,param;if(unit->value>unit->bound){param=p->upper;D2_ASSERT(version>=1&&version<=3);low=p->relative?data->width-2:0;high=2;}else{param=p->lower;D2_ASSERT(version>=1&&version<=3);low=2;high=p->relative?data->height-2:0;}sub_00000001402F3BA0(version,unit,low,high,param,p->layer,false);}}}


