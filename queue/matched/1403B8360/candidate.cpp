#include "D2Assert.h"
struct State{char pad[0x11];unsigned char active;char pad2;unsigned char state,phase;char pad3[0x1b];unsigned char done;char pad4[3];unsigned char result;};
struct Bits{unsigned char* data;};
// 0x1403B8360
bool sub_00000001403B8360(State* state,void*,void*,Bits* bits,unsigned char* out){D2_ASSERT(bits);if(!(bits->data[14]&1)){*out=0;return true;}if(state->done){*out=state->result;return true;}*out=0;unsigned char flags=bits->data[28];if(flags&1)return true;if(flags&8){*out=5;return true;}if(flags&16){*out=6;return true;}if(state->active){if(flags&32){*out=state->state;return true;}if(state->phase<3){*out=state->state;return true;}*out=12;}return true;}
