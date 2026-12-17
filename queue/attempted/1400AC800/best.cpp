#include "D2Assert.h"
using U64=unsigned long long;
struct Unit{char prefix[0x28];unsigned seed;};
Unit*sub_0000000140073B10(int); // 0x140073B10
extern int g_PlayerIndex; // 0x141EBE5EC
using Time64=long long;
Time64 common_time(Time64*); // 0x14157A840
struct State{unsigned words[624];unsigned index;};extern State g_0000000141F791F0; // 0x141F791F0
// non-original initializer token represents the actual guarded global engine initialization; no additional storage is part of the state view.
struct Initializer{__forceinline Initializer(State*state){unsigned value;if(sub_0000000140073B10(g_PlayerIndex)){auto unit=sub_0000000140073B10(g_PlayerIndex);D2_ASSERT(unit);value=unit->seed;}else value=(unsigned)common_time(nullptr);if(!value)value=1;state->words[0]=value;for(U64 i=1;i<624;++i){unsigned previous=state->words[i-1];state->words[i]=0x6c078965u*(previous^(previous>>30))+(unsigned)i;}state->index=624;}};
// 0x1400AC800
State*sub_00000001400AC800(){auto state=&g_0000000141F791F0;static Initializer initialize(state);return state;}
