
## 2r-lanes0406-esk (esk), 2026-12-16 21:02:03

Original-image compatibility: guarded runner uses authenticated original88ea, recovered and absent ranges excluded. Fresh source reconstruction; reviewed full brief.

Four grounded probes: prior exact08D9D0 with capacity60, composed capacity masking, split four/59-bit init view, real base/member constructor. All212 B vs233 B: optimizer collapses initial metadata to constant, original retains read/mask/or sequence. Different borrowed-capacity assignment similarly retains read/and unlike target direct constant. No exhaustive mask steering; needs actual original metadata constructor context. Canonical string/grow declaration retained. Dropping the unhelpful split view is safe; current real constructor source is preserved.
```cpp
#include <string.h>
struct String_140035890 {char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;String_140035890(char* buffer):pData(buffer),nSize(0),nCapacity(15),bNotOwned(1){buffer[0]=0;}};
void sub_000000014005CEC0(String_140035890*,unsigned long long); // 0x000000014005CEC0
struct String_1404D4C60:String_140035890 {char local[60];String_1404D4C60(String_140035890*);};
// Initializes a short string and takes owned storage, otherwise copies the source text.
// 0x00000001404D4C60
String_1404D4C60::String_1404D4C60(String_140035890* q):String_140035890(local){auto p=this;const char* data=q->pData;
 if(!q->bNotOwned){p->pData=q->pData;p->bNotOwned=0;p->nSize=q->nSize;p->nCapacity=q->nCapacity;q->nCapacity=60;q->bNotOwned=1;}else {auto n=q->nSize;p->nCapacity=60;sub_000000014005CEC0(p,n);if(n)memcpy(p->pData,data,n);p->pData[n]=0;p->nSize=n;}}

```
