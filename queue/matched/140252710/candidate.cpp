#include "D2Assert.h"
struct Data_140252710{char unknown[0x2C];int multiplier;char unknown30[4];int alternative;};
struct Source_140252710{void* unknown;Data_140252710* data;char unknown10[0x10];unsigned char type;};
extern int g_00000001418FF9C8; // 0x00000001418FF9C8
extern int g_00000001418FF9D4; // 0x00000001418FF9D4
extern int g_00000001418FFA28; // 0x00000001418FFA28
extern int g_00000001418FFA34; // 0x00000001418FFA34
extern int g_00000001418FFA78; // 0x00000001418FFA78
extern int g_00000001418FFA84; // 0x00000001418FFA84
void sub_0000000140252520(unsigned char,Source_140252710*,void*,int,int,int); // 0x0000000140252520
// Inferred category range scaling; ordinary signed-integer to float conversion reproduces the native packed conversion.
// 0x0000000140252710
void sub_0000000140252710(unsigned char version,Source_140252710* source,void* output,int,float scale,int){
 D2_ASSERT(source);
 auto data=source->data;int first,last;
 if(source->type==3){last=g_00000001418FF9D4;first=g_00000001418FF9C8;}
 else if(!data->alternative){last=g_00000001418FFA34;first=g_00000001418FFA28;}
 else{last=g_00000001418FFA84;first=g_00000001418FFA78;}
 int value=(last-first)*data->multiplier;
 int scaled=(int)((float)value*scale);
 sub_0000000140252520(version,source,output,2,scaled,0);
}


