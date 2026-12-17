#include <string.h>
struct String_14005CEC0 {char* pData;unsigned long long nSize,nCapacity:63,bNotOwned:1;};
void sub_000000014005CEC0(String_14005CEC0*,unsigned long long); // 0x000000014005CEC0
// Non-original derived inline-storage view; the observed constructor publishes limits15 then127.

// Non-original packed metadata setter publishes the observed capacity/ownership word together.
inline void SetMetadata_1404D4A20(String_14005CEC0* p,unsigned long long tag){*(unsigned long long*)((char*)p+16)=tag;}
// Adopts owned text or copies borrowed text into destination storage.
// 0x00000001404D4A20
String_14005CEC0* sub_00000001404D4A20(String_14005CEC0* p,String_14005CEC0* q){p->nSize=0;p->pData=(char*)(p+1);SetMetadata_1404D4A20(p,0x800000000000000full);p->pData[0]=0;auto data=q->pData;if(!q->bNotOwned){p->pData=data;p->bNotOwned=0;p->nSize=q->nSize;p->nCapacity=q->nCapacity;SetMetadata_1404D4A20(q,0x800000000000007full);}else{p->nCapacity|=127;auto length=q->nSize;sub_000000014005CEC0(p,length);if(length)memcpy(p->pData,data,length);p->pData[length]=0;p->nSize=length;}return p;}
