
## 2r-lanes0406-esk (esk), 2026-12-16 22:00:32

Original-image compatibility: authenticated original88ea guarded runner; recovered and missing pages excluded. Full brief reviewed.

Eleven probes plus final cleanup compile. Ordinary inline leaves Range outlined171 B; forceinline reproduces two recurrence paths. Actual Codex SEED_RollRandomNumber/Limited body and GetItemSeed/TestItemFlag variants documented. Closest staged integer mask helper335 B,328 after one legitimate dropped FOG message setup, versus323 B target. First mask path chooses branchless CMOVNS and zeroR9 instead of original signed branch/zeroEAX; item seed thenusesR10 versusR9. Actual Codex flag-helper spelling348/341 B. Bool/64-bit mask returns337..338 normalized, rejected. Volatile independent item-data snapshot is explicitly non-original and only preserves the observed pointer reload. Unit/item seed offsets28/4, multiplier6AC690C5 and inclusive-limit behavior are native-proved; canonical fields retained. Original item-preview helper IR remains missing. No invented external callees or normalization changes.
```cpp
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

```

## 2r-mkh0 (esk), 2026-12-18 16:09:00

Fresh-owner source-led retry after successful Prop17 caller mapping: known ordinary ITEMMODS_RollPropertyValue, new full imported refs/d2r93847/unpaired/1403D5860.cpp plus actual high-flag wrapper refs/d2r93847/inline/14036D4D0.cpp. Complete earlier11attempt notes read; no staged MaxFlags/volatile variant repeated. Actual Codex ITEMS/Items.cpp821 raw flag getter is nullable and returns integer mask without old93847 extra data assertions; keep current real UnitType assertion only (primary raw helper has no data asserts), flagspecificallyhigh wrapper returns!=0. Actual classic ItemMods.cpp1713 duplicates item/unit inclusive RNG ranges; developer forced-max global absent in actual currentbody andclassicbase, not fakedconst. Real gameplay PRNG seed only, no cryptographic work.
Two bounded fresh full-source probes: imported sharedseed main merges ranges210normalized/native323; actual classic separate item/unit returnRange restores dualrecurrences331normalized/native323. Does not improve earlier closest328; source raw flag/high-wrapper artifact is now grounded but C2 still uses different preview-flag/pointer phases. No broad grammar, no unproved barriers/volatile/extra uses/flags. Current fresh source semantically grounded, not exact; older best preserved by normal queue protocol. Full source in local candidate.cpp/shared-seed210.cpp. Final logged DIFF then normalrelease. Official exact pinned reference/stock tools only; ordinary retail UnitType assertion unchanged, one reporter-message setup normalization.
