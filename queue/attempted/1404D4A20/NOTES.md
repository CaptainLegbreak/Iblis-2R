
## 2r-lanes0406-esk (esk), 2026-12-16 22:56:06

Inline string move initialization199 B. Baseline bitfield-only metadata236; explicit packed64 metadata helper206. Remaining native redundant AND of known initial high15 tag to15 and OR initialtag127 versus ours folded constant stores. Own source aliases canonical String_14005CEC0 and inferred128 B inline storage (native default limit15 then borrowed limit127); observed source ownership reset sets capacity high127 only, retains source data/count. Writing terminator through pData instead ofstorage, prefix-only canonical pointer layout, and forceinline transfer helper all target-inert206. Need actual constructor/metadata helper IR; do not invent side effects just to un-fold constants.

Original-image compatibility: guarded runnerSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; excluded recovered pages untouched. Pinned settings/flags unchanged.

```cpp
#include <string.h>
struct String_14005CEC0 {char* pData;unsigned long long nSize,nCapacity:63,bNotOwned:1;};
void sub_000000014005CEC0(String_14005CEC0*,unsigned long long); // 0x000000014005CEC0
// Non-original derived inline-storage view; the observed constructor publishes limits15 then127.
struct String_1404D4A20 : String_14005CEC0 {char storage[128];};
// Non-original packed metadata setter publishes the observed capacity/ownership word together.
inline void SetMetadata_1404D4A20(String_14005CEC0* p,unsigned long long tag){*(unsigned long long*)((char*)p+16)=tag;}
// Adopts owned text or copies borrowed text into destination storage.
// 0x00000001404D4A20
String_1404D4A20* sub_00000001404D4A20(String_1404D4A20* p,String_14005CEC0* q){p->nSize=0;p->pData=p->storage;SetMetadata_1404D4A20(p,0x800000000000000full);p->storage[0]=0;auto data=q->pData;if(!q->bNotOwned){p->pData=data;p->bNotOwned=0;p->nSize=q->nSize;p->nCapacity=q->nCapacity;SetMetadata_1404D4A20(q,0x800000000000007full);}else{p->nCapacity|=127;auto length=q->nSize;sub_000000014005CEC0(p,length);if(length)memcpy(p->pData,data,length);p->pData[length]=0;p->nSize=length;}return p;}

```
