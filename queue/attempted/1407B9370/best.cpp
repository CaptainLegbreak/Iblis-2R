#include <string.h>
struct String_140035890{char*pData;unsigned long long nSize;union{struct{unsigned long long nCapacity:63;unsigned long long bNotOwned:1;};unsigned long long flags;};};
void sub_000000014005CEC0(String_140035890*,unsigned long long); // 0x000000014005CEC0
struct String_7B9370:String_140035890{char storage[50];};
// Non-original observed string move/copy prefix and ownership transitions; source reset preserves its data/size exactly as native.
// 0x00000001407B9370
String_7B9370*sub_00000001407B9370(String_7B9370*p,String_140035890*source){p->nSize=0;p->pData=p->storage;p->nCapacity=15;p->flags|=0x8000000000000000ull;p->storage[0]=0;auto text=source->pData;if(!source->bNotOwned){p->pData=text;p->bNotOwned=0;p->nSize=source->nSize;p->nCapacity=source->nCapacity;source->nCapacity=49;source->bNotOwned=1;return p;}auto size=source->nSize;p->nCapacity=49;sub_000000014005CEC0(p,size);if(size)memcpy(p->pData,text,size);p->pData[size]=0;p->nSize=size;return p;}

