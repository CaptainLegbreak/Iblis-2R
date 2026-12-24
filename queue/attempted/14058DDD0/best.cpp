#include <xmmintrin.h>
struct Transition{unsigned unknown;float duration;int id;bool active;char gapD[3];float elapsed;};
struct State{char prefix[0xF090];Transition* transition;};
State* sub_00000001407EA880(void*); // 0x00000001407EA880
// iblis: differs actual observed context RCX and state pointer return, legacy void() placeholder.
void sub_000000014089E850(void*,int,bool); // 0x000000014089E850
inline int Current(State* state){auto p=state->transition;if(!p)return -1;if(!p->active)return -1;return p->id;}
// 0x000000014058DDD0
void sub_000000014058DDD0(void* context,int id,bool enabled,bool reset){auto state=sub_00000001407EA880(context);int current=Current(state);auto p=state->transition;if(enabled){if(current!=id)sub_000000014089E850(reinterpret_cast<char*>(state)+0xEEF0,id,reset);}else if(current==id&&p){float remaining=p->duration-p->elapsed;p->active=false;float result=0.f;if(!reset)result=remaining<0.f?0.f:remaining;state->transition->elapsed=result;}}



