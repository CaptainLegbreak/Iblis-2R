#include "D2Assert.h"
struct Game{char pad[0x106];unsigned char version;};
struct State{void* unused;Game* game;char pad[4];unsigned char phase;};
struct Bits{unsigned char* data;};
// QUESTRECORD-style fixed/dynamic bit accessor, reconstructed from the observed16bit-per-quest record layout.
inline int Flag(Bits* bits,int quest,int state){static const int masks[8]={1,2,4,8,16,32,64,128};int bit=quest*16+state;return bits->data[bit>>3]&masks[bit&7];}
// 0x1403E6940
bool sub_00000001403E6940(State* state,unsigned short id,void*,Bits* bits){if(id==367){D2_ASSERT(bits);int done=Flag(bits,26,0);if(done||Flag(bits,26,15)||state->phase!=1){auto game=state->game;if(game->version==1){if(done&&Flag(bits,26,7))return true;return false;}if(done&&!Flag(bits,26,9))return true;return false;}return true;}if(id==246){if(state->game->version==1){D2_ASSERT(bits);if(Flag(bits,26,0)&&Flag(bits,26,6))return true;return false;}D2_ASSERT(bits);if(Flag(bits,26,0)&&!Flag(bits,26,8))return true;}return false;}
