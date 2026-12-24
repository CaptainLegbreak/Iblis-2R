#include <cstring>
#include "D2Assert.h"
struct Seed_1ABF70{unsigned int low,high;};
struct Unit{char pad0[0x28];Seed_1ABF70 seed;};
Unit*sub_000000014006B290(int); // 0x000000014006B290
extern int g_0000000141DD2314; // 0x0000000141DD2314
extern Seed_1ABF70 g_0000000141E7D628; // 0x0000000141E7D628
// iblis: differs physical adjacent low/high seed DWORD view, not a different object.
template<class T>T __cdecl common_time(T*const);
// Non-original initializer token models the actual guarded global seed initialization without manufacturing a stored flag.
struct Initialize_1ABF70{Initialize_1ABF70(){g_0000000141E7D628.low=(unsigned)common_time<long long>(nullptr);memset(&g_0000000141E7D628.high,0,sizeof(g_0000000141E7D628.high));}};
// Actual D2MOO D2Seed.h RollRandomNumber/RollLimitedRandomNumber arithmetic; D2R split DWORD writes are observed.
inline unsigned long long Roll_1ABF70(Seed_1ABF70*seed){unsigned long long value=seed->high+0x6ac690c5LL*seed->low;seed->low=(unsigned)value;seed->high=(unsigned)(value>>32);return value;}
inline unsigned Limited_1ABF70(Seed_1ABF70*seed,int max){if(max>0){if((max-1)&max)return (unsigned)Roll_1ABF70(seed)%max;else return Roll_1ABF70(seed)&(max-1);}return 0;}
// 0x000000014016E620
int sub_000000014016E620(int max){static Initialize_1ABF70 initialize;if(!sub_000000014006B290(g_0000000141DD2314))return Limited_1ABF70(&g_0000000141E7D628,max);auto unit=sub_000000014006B290(g_0000000141DD2314);D2_ASSERT(unit);return Limited_1ABF70(&unit->seed,max);}




