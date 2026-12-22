#include "D2Assert.h"
struct State{char pad[0x11];unsigned char active;char pad2;unsigned char state,phase;char pad3[0x2db];int index;};
struct Bits{unsigned char* data;};
static const int g_dwBitMasks[]={1,2,4,8,16,32,64,128};
inline int Test(Bits* bits,int quest,int state){long long bit=(long long)(quest<<4)+state;return g_dwBitMasks[(unsigned int)bit&7]&bits->data[bit>>3];}
// 0x140386460
bool sub_0000000140386460(State* state,void*,void*,Bits* bits,unsigned char* output){*output=0;D2_ASSERT(bits);unsigned char first=bits->data[0x46];if((first&2)||(bits->data[0x47]&0x20)){if(Test(bits,state->index,5)){*output=4;return true;}*output=3;return true;}if(state->active&&!(first&1)){if(bits->data[0x47]&0x40){*output=12;return true;}if(state->phase<5)*output=state->state;}return true;}
