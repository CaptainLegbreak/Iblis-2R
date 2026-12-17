#include <string.h>
struct String_140035890 {char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};
void sub_000000014005CEC0(String_140035890*,unsigned long long); // 0x000000014005CEC0
struct String_14008D9D0:String_140035890 {char local[16];};
// Initializes a short string and takes owned storage, otherwise copies the source text.
// 0x000000014008D9D0
String_14008D9D0* sub_000000014008D9D0(String_14008D9D0* p,String_140035890* q){p->nSize=0;p->pData=p->local;p->nCapacity=15;p->bNotOwned=1;p->local[0]=0;const char* data=q->pData;
 if(!q->bNotOwned){p->pData=q->pData;p->bNotOwned=0;p->nSize=q->nSize;p->nCapacity=q->nCapacity;q->nCapacity=255;q->bNotOwned=1;}else {auto n=q->nSize;p->nCapacity=255;sub_000000014005CEC0(p,n);if(n)memcpy(p->pData,data,n);p->pData[n]=0;p->nSize=n;}return p;}
