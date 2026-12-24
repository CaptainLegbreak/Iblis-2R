
## 2r-lanes0406-esk (esk), 2026-12-17 01:10:26

Four sourceprobes. Referencearrayassignment guardcomparesdataaddresses, releasesoldrefs throughsignednegative64indexderived32NEG, count0 thenvalidsource/Reserve7EA450, constructsnewrefs withnullableplacementnew. NativeclassRefdestructor snapshotsControl* acrossInterlockedExchangeAdd; baseline206B rereadarrayslotafteratomic andwrong pointerdifferenceSAR3. Correctsnapshot andbyteoffsetconstructor-sourceviewremoveextra reread/SAR,197/207B. Native savesRBXunconditionally andRSI20/RDIpush, oursdefersRBXsaveinsideguard; nativeoldcountR8D insteadEAX, nativecopycountTESTEBX retainedafterstore andR9counter/R10base/RDXcurrent; oursprovesredundantzeroTESTaway, allocatesR8counter/R9base/RCXcurrent. Separate constructionboundary andmemsetcount-clearinert197B, discarded. ExactRefcopy/Destroy8 semantics retained; current197B source preferredforclarityeveniftoolbest206B bysizescore. No originalsmart-pointerclassnameclaimed; privateRef/Arrayprefixlabellednon-original. Nativecur-null guard naturallyfromnothrowplacementnew, no syntheticzero-pointerchecksadded.
Original-image compatibility: mandatory iblis_original_image.py originalSHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered/missingpagesexcluded. No gameexecution/flagschanges.

Currentcorrectsnapshot/byteoffsetsource:
```cpp
#include <intrin.h>
inline void* operator new(unsigned long long,void* p)noexcept{return p;}
struct Array_140779330;
bool sub_0000000140779330(Array_140779330*,unsigned int); // 0x0000000140779330
// Non-original observed intrusive shared-reference and array prefixes.
struct Control_F69AD0{virtual void Slot0();virtual void Destroy();volatile long refs;};
struct Ref_F69AD0{Control_F69AD0* pointer;Ref_F69AD0(const Ref_F69AD0& other){pointer=other.pointer;if(pointer)_InterlockedIncrement(&pointer->refs);}~Ref_F69AD0(){Control_F69AD0* p=pointer;if(p&&_InterlockedExchangeAdd(&p->refs,-1)==1)p->Destroy();}};
struct Array_F69AD0{Ref_F69AD0* data;unsigned int size,capacity;};
// Replaces shared-reference contents, releasing old references before copying and retaining new ones.
// 0x0000000140EE57A0
void sub_0000000140EE57A0(Array_F69AD0* p,const Array_F69AD0* other){if(other->data!=p->data){Ref_F69AD0* end=p->data+p->size;long long index=(int)(0u-p->size);while(index<0){end[index].~Ref_F69AD0();++index;}p->size=0;if(other->data){unsigned int count=other->size;if((unsigned int)count){if((unsigned int)count>p->capacity&&!sub_0000000140779330((Array_140779330*)p,(unsigned int)count))return;Ref_F69AD0* begin=p->data;p->size=(unsigned int)count;if(count){Ref_F69AD0* current=begin;unsigned long long remaining=count;do{new(current)Ref_F69AD0(*(Ref_F69AD0*)((char*)other->data+((char*)current-(char*)begin)));++current;}while(--remaining);}}}}}

```
