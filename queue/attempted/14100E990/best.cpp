#include <stdint.h>
struct Counter_14100E990{char unk0[0x24];unsigned int nCount;};
// 0x000000014100E990
void sub_000000014100E990(Counter_14100E990* pThis,const char* pBegin,const char* pEnd)
{
 unsigned int n=pThis->nCount;uintptr_t p=(uintptr_t)pBegin,end=(uintptr_t)pEnd;uintptr_t finalEnd=end;
 while(p&15){if(p>=end)break;++n;p+=12;}
 while(p<=end-48){n+=4;p+=48;}
 while(p<finalEnd){++n;p+=12;}
 pThis->nCount=n;
}

