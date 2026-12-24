#include "D2Assert.h"
using U64=unsigned long long;
struct Unit{char prefix[0x28];unsigned seed;};
Unit*sub_000000014006B290(int); // 0x14006B290
extern int g_PlayerIndex; // 0x141DD2314
using Time64=long long;
Time64 common_time(Time64*); // 0x1414E7F94
struct State{unsigned words[624];unsigned index;};extern State g_0000000141E89DE0; // 0x141E89DE0
// non-original initializer token represents the actual guarded global engine initialization; no additional storage is part of the state view.
struct Initializer{__forceinline Initializer(State*state){unsigned value;if(sub_000000014006B290(g_PlayerIndex)){auto unit=sub_000000014006B290(g_PlayerIndex);D2_ASSERT(unit);value=unit->seed;}else value=(unsigned)common_time(nullptr);if(!value)value=1;state->words[0]=value;for(U64 i=1;i<624;++i){unsigned previous=state->words[i-1];state->words[i]=0x6c078965u*(previous^(previous>>30))+(unsigned)i;}state->index=624;}};
// 0x14009BA80
State*sub_000000014009BA80(){auto state=&g_0000000141E89DE0;static Initializer initialize(state);return state;}
