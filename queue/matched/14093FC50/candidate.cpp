
#include <intrin.h>
struct Buffer_140939090{void** pData;unsigned long long nSize,nCapacity;};
void** sub_0000000140939090(Buffer_140939090*,unsigned long long); // 0x0000000140939090
struct Ref_14093FC50{long volatile nRefs;};
struct Object_14093FC50:Buffer_140939090{void* aInline[15];Object_14093FC50(const Object_14093FC50&);};
// 0x000000014093FC50
Object_14093FC50::Object_14093FC50(const Object_14093FC50& other){nSize=0;pData=aInline;nCapacity=0x800000000000000FULL;void** first=other.pData;void** last=first+other.nSize;unsigned long long n=last-first;if(n){void** out=sub_0000000140939090(this,n);for(;first!=last;++first,++out){void* p=*first;*out=p;if(p)_InterlockedExchangeAdd(&static_cast<Ref_14093FC50*>(p)->nRefs,1);}nSize=n;}}
