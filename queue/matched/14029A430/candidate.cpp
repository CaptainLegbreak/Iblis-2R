#include "D2Assert.h"
struct Data_14029A430{char unknown[0x2C];int multiplier;char unknown30[4];int alternative;};
struct Source_14029A430{void* unknown;Data_14029A430* data;char unknown10[0x10];unsigned char type;};
extern int g_00000001419EEA38; // 0x00000001419EEA38
extern int g_00000001419EEA44; // 0x00000001419EEA44
extern int g_00000001419EEA98; // 0x00000001419EEA98
extern int g_00000001419EEAA4; // 0x00000001419EEAA4
extern int g_00000001419EEAE8; // 0x00000001419EEAE8
extern int g_00000001419EEAF4; // 0x00000001419EEAF4
void sub_000000014029A240(unsigned char,Source_14029A430*,void*,int,int,int); // 0x000000014029A240
// Inferred category range scaling; ordinary signed-integer to float conversion reproduces the native packed conversion.
// 0x000000014029A430
void sub_000000014029A430(unsigned char version,Source_14029A430* source,void* output,int,float scale,int){
 D2_ASSERT(source);
 auto data=source->data;int first,last;
 if(source->type==3){last=g_00000001419EEA44;first=g_00000001419EEA38;}
 else if(!data->alternative){last=g_00000001419EEAA4;first=g_00000001419EEA98;}
 else{last=g_00000001419EEAF4;first=g_00000001419EEAE8;}
 int value=(last-first)*data->multiplier;
 int scaled=(int)((float)value*scale);
 sub_000000014029A240(version,source,output,2,scaled,0);
}


