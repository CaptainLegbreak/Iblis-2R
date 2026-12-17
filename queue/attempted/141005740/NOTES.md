
## 2r-lanes0406-esk (esk), 2026-12-17 00:15:52

# Bounded source reconstruction, not exact
Native returns direct indexed float when selected>=0; otherwise loads16B range snapshot at18, then reduces1.0f with MINSS across consecutive-distinct uint32 indices, initialpreviousFFFFFFFF. Directselected index unsigned field with signedguard avoids spuriousMOVSXD. Initial source had erroneous naturally aligned __m128i fieldselected30 instead28; immediately corrected tobytearrayprefix, don't retain that first draft. Only explicit loadu floatbitcast reproduces observed MOVUPS snapshot. Minimal natural intrinsic loop93B; manually unrolledfour-step intrinsic loop187B (current fencedsource), versus original196B. Current correctsource reproduces MINSS NaN secondoperand selection, fourupdates, previouscache, scalar tail; originalrounds pointerbyte difference(+3)&~3 forbulkdecision, while sourceoptimizer recognizes count*4 and folds it, then allocates resultXMM2 vsnativeXMM3. Explicit manual unroll scalar comparison184B but distinctNaN semantics, not preferred. Natural scalar/std::min loops219B andCOMISS/branches; bothoperandorder stdmin testedinert. Tenprobesincludingfreshreceipt, no exact. Avoid another identical min-spelling family; likely actual returnedrangevalue class/later IR alias phase required to retain opaque pointerdistance and resultregister.
Original-image compatibility: mandatory iblis_original_image.py originalSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; missing/recoveredpages excluded, no game execution/flags changes.

Current semantically audited source (tool distance unavailable for truncated compared extent, preserve this instead of first erroneousselectedoffset draft):
```cpp
#include <emmintrin.h>
// Non-original SSE snapshot view of the index range and direct selection prefix.
struct Values_1005740{char pad[0x38];float* values;};
struct Entry_1005740{char pad0[0x10];Values_1005740* values;char range[16];unsigned int selected;};
struct Owner_1005740{void* pad;Entry_1005740* entry;};
// Selects a direct value or takes the minimum across consecutive distinct range indices.
// 0x0000000141005740
float sub_0000000141005740(Owner_1005740* p){Entry_1005740* e=p->entry;float* values=e->values->values;if((int)e->selected>=0)return values[e->selected];__m128i range=_mm_castps_si128(_mm_loadu_ps((float*)((char*)e+0x18)));unsigned int* begin=(unsigned int*)_mm_cvtsi128_si64(range);unsigned int count=(unsigned int)_mm_cvtsi128_si32(_mm_srli_si128(range,8));unsigned int* end=begin+count;unsigned int previous=~0u;__m128 result=_mm_set_ss(1.0f);auto update=[&](){unsigned int index=*begin;if(previous!=index){result=_mm_min_ss(result,_mm_load_ss(values+index));previous=index;}++begin;};if(begin<end){unsigned long long bytes=((char*)end-(char*)begin+3)&~3ull;if(bytes>=16){unsigned int* limit=end-3;do{update();update();update();update();}while(begin<limit);}while(begin<end)update();}return _mm_cvtss_f32(result);}


```
