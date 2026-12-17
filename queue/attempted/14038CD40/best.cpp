#include "D2Assert.h"
struct State{char pad[0x11];unsigned char active;char pad2[2];unsigned char mode;char pad3[0x2db];int index;};
struct Bits{unsigned char* data;};
extern const int g_dwBitMasks[]; // 0x14165ABB0
inline bool Test(Bits* bits,long long bit){return (bits->data[bit>>3]&g_dwBitMasks[bit&7])!=0;}
// 0x14038CD40
bool sub_000000014038CD40(State* state,unsigned short id,void*,Bits* bits){if(id!=512)return false;if(state->mode==1){D2_ASSERT(bits);unsigned char flags=bits->data[0x4a];if(flags&1)goto Ready;if(!(flags&2))return false;Ready:long long base=state->index<<4;if(bits->data[base>>3]&1)return false;if(Test(bits,base+1))return false;return true;}int index=state->index;D2_ASSERT(bits);long long base=index<<4;if(!Test(bits,base+13))return false;if(bits->data[0x4c]&16)return false;return true;}
