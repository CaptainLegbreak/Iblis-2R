#include <stdint.h>
struct Counter_141092C60{char unk0[0x24];unsigned int nCount;};
// 0x0000000141092C60
void sub_0000000141092C60(Counter_141092C60* pThis,const char* pBegin,const char* pEnd)
{
 unsigned int n=pThis->nCount;uintptr_t p=(uintptr_t)pBegin,end=(uintptr_t)pEnd;uintptr_t finalEnd=end;
 while(p&15){if(p>=end)break;++n;p+=12;}
 while(p<=end-48){n+=4;p+=48;}
 while(p<finalEnd){++n;p+=12;}
 pThis->nCount=n;
}

