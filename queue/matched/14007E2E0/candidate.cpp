#include <string.h>
struct String_1400357E0 {
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
struct String_14007E2E0:String_1400357E0 {char local[16];};
// Initializes a short string and takes owned storage, otherwise copies the source text.
// 0x000000014007E2E0
String_14007E2E0* sub_000000014007E2E0(String_14007E2E0* p,String_1400357E0* q){p->nSize=0;p->pData=p->local;p->nCapacity=15;p->bNotOwned=1;p->local[0]=0;const char* data=q->pData;
 if(!q->bNotOwned){p->pData=q->pData;p->bNotOwned=0;p->nSize=q->nSize;p->nCapacity=q->nCapacity;q->nCapacity=255;q->bNotOwned=1;}else {auto n=q->nSize;p->nCapacity=255;p->reserve(n);if(n)memcpy(p->pData,data,n);p->pData[n]=0;p->nSize=n;}return p;}
