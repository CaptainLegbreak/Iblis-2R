#include "D2Assert.h"
struct State{char pad[0x14];unsigned char phase;char pad2[0x2db];int index;};
struct Bits{unsigned char* data;};
extern const int g_dwBitMasks[]; // 0x14165ABB0
inline int Test(Bits* bits,int quest,int state){long long bit=(long long)(quest<<4)+state;return bits->data[bit>>3]&(unsigned char)g_dwBitMasks[bit&7];}
// 0x140388220
bool sub_0000000140388220(State* state,unsigned short id,void*,Bits* bits){
 if(id==515){if(state->phase==1){int index=state->index;D2_ASSERT(bits);if(bits->data[(long long)(index<<4)>>3]&1)return false;if(!Test(bits,index,1))return true;}else{int index=state->index;D2_ASSERT(bits);if(Test(bits,index,1))return true;}return false;}
 if(id==534){D2_ASSERT(bits);if(!(bits->data[72]&1)&&!(bits->data[72]&2))return true;}return false;
}
