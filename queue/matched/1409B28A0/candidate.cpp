
#include <intrin.h>
struct Buffer_1409ABCE0{void** pData;unsigned long long nSize,nCapacity;};
void** sub_00000001409ABCE0(Buffer_1409ABCE0*,unsigned long long); // 0x00000001409ABCE0
struct Ref_1409B28A0{long volatile nRefs;};
struct Object_1409B28A0:Buffer_1409ABCE0{void* aInline[15];Object_1409B28A0(const Object_1409B28A0&);};
// 0x00000001409B28A0
Object_1409B28A0::Object_1409B28A0(const Object_1409B28A0& other){nSize=0;pData=aInline;nCapacity=0x800000000000000FULL;void** first=other.pData;void** last=first+other.nSize;unsigned long long n=last-first;if(n){void** out=sub_00000001409ABCE0(this,n);for(;first!=last;++first,++out){void* p=*first;*out=p;if(p)_InterlockedExchangeAdd(&static_cast<Ref_1409B28A0*>(p)->nRefs,1);}nSize=n;}}
