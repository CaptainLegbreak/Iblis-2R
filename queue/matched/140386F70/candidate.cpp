#include "D2Assert.h"
struct State{char pad[0x11];unsigned char active;char pad2[2];unsigned char mode;char pad3[0x2db];int index;};
struct Bits{unsigned char* data;};
extern int g_dwBitMasks[];   // 0x000000014165ABB0
inline int Test(Bits* bits,long long bit){return bits->data[bit>>3]&g_dwBitMasks[bit&7];}
// 0x140386F70
bool sub_0000000140386F70(State* state,unsigned short id,void*,Bits* bits){if(id!=511)return false;int index=state->index;D2_ASSERT(bits);int base=index<<4;int one=Test(bits,(long long)base+1);if(one&&!Test(bits,(long long)base+5))return true;if(state->active&&state->mode==1&&!(bits->data[(long long)base>>3]&1)&&!one)return true;return false;}
