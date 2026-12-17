#include "D2Assert.h"
#include <utility>
struct D2SeedStrc {unsigned nLowSeed,nHighSeed;};
struct D2ItemDataStrc {int dwQualityNo;D2SeedStrc pSeed;char gap0c[12];unsigned dwItemFlags;};
struct D2UnitStrc {int dwUnitType;char gap04[12];D2ItemDataStrc* pItemData;char gap18[16];D2SeedStrc pSeed;};
// Real Codex seed recurrence and limited-roll body, D2Common/UNITS/Missile.cpp.
__forceinline unsigned Roll_1402D1030(D2SeedStrc* p){unsigned long long n=(unsigned long long)p->nLowSeed*0x6ac690c5+p->nHighSeed;p->nHighSeed=(unsigned)(n>>32);p->nLowSeed=(unsigned)n;return (unsigned)n;}
__forceinline unsigned Limited_1402D1030(D2SeedStrc* p,int limit){if(limit<=0)return 0;if((limit&(limit-1))!=0)return Roll_1402D1030(p)%(unsigned)limit;return Roll_1402D1030(p)&(limit-1);}
inline unsigned MaxFlags_1402D1030(unsigned flags){if((int)flags<0)return flags&0x10000000;return 0;}
inline unsigned ItemMax_1402D1030(D2UnitStrc* p){if(auto d=p->pItemData){return MaxFlags_1402D1030(d->dwItemFlags);}return 0;}
__forceinline int Range_1402D1030(D2SeedStrc* seed,int low,int high){if(low>=high)return low;return low+Limited_1402D1030(seed,high-low+1);}
// Rolls an inclusive unit-seed range, honoring item preview maximum/minimum flags.
// 0x00000001402D1030
int sub_00000001402D1030(D2UnitStrc* p,int low,int high){if(low==high)return low;if(low>high)std::swap(low,high);D2_ASSERT(p);if(p->dwUnitType==4){if(ItemMax_1402D1030(p))return high;// non-original: preserve the observed independent item-data pointer reload; original synchronization semantics are unknown.
 auto data=*(D2ItemDataStrc* const volatile*)&p->pItemData;if(data && (int)data->dwItemFlags<0)return low;auto seed=data?&data->pSeed:nullptr;return Range_1402D1030(seed,low,high);}return Range_1402D1030(&p->pSeed,low,high);}
