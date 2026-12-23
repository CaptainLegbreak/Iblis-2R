#include "D2Assert.h"
struct State{char pad[0x11];unsigned char active;char pad2[2];unsigned char mode;char pad3[0x2db];int index;};
struct Bits{unsigned char* data;};
extern int g_dwBitMasks[];   // 0x000000014165ABB0
inline bool Test(Bits* bits,long long bit){return (bits->data[bit>>3]&g_dwBitMasks[bit&7])!=0;}
// 0x14040C490
bool sub_000000014040C490(State* state,unsigned short id,void*,Bits* bits){int index=state->index;D2_ASSERT(bits);long long base=index<<4;if(bits->data[base>>3]&1)return false;if(Test(bits,base+1)){if(id==175||id==176||id==177||id==198||id==199||id==200||id==201||id==202||id==210)return true;if(id==244)return true;}else if(id==177&&state->mode==1)return true;return false;}
