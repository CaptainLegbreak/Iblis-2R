#include <cstring>
#include "D2Assert.h"
struct Seed_1ABF70{unsigned int low,high;};
struct Unit{char pad0[0x28];Seed_1ABF70 seed;};
Unit*sub_0000000140073B10(int); // 0x0000000140073B10
extern int g_0000000141EBE5EC; // 0x0000000141EBE5EC
extern Seed_1ABF70 g_0000000141F6C8A8; // 0x0000000141F6C8A8
// iblis: differs physical adjacent low/high seed DWORD view, not a different object.
template<class T>T __cdecl common_time(T*const);
// Non-original initializer token models the actual guarded global seed initialization without manufacturing a stored flag.
struct Initialize_1ABF70{Initialize_1ABF70(){g_0000000141F6C8A8.low=(unsigned)common_time<long long>(nullptr);memset(&g_0000000141F6C8A8.high,0,sizeof(g_0000000141F6C8A8.high));}};
// Actual D2MOO D2Seed.h RollRandomNumber/RollLimitedRandomNumber arithmetic; D2R split DWORD writes are observed.
inline unsigned long long Roll_1ABF70(Seed_1ABF70*seed){unsigned long long value=seed->high+0x6ac690c5LL*seed->low;seed->low=(unsigned)value;seed->high=(unsigned)(value>>32);return value;}
inline unsigned Limited_1ABF70(Seed_1ABF70*seed,int max){if(max>0){if((max-1)&max)return (unsigned)Roll_1ABF70(seed)%max;else return Roll_1ABF70(seed)&(max-1);}return 0;}
// 0x00000001401ABF70
int sub_00000001401ABF70(int max){static Initialize_1ABF70 initialize;if(!sub_0000000140073B10(g_0000000141EBE5EC))return Limited_1ABF70(&g_0000000141F6C8A8,max);auto unit=sub_0000000140073B10(g_0000000141EBE5EC);D2_ASSERT(unit);return Limited_1ABF70(&unit->seed,max);}




