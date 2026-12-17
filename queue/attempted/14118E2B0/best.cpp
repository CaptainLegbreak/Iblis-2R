#include <new>
#include <string.h>
#pragma intrinsic(memcpy)
#include <utility>
#include <algorithm>
struct Stream_140753F60{void*pVtbl;unsigned char*pNext;unsigned char*pEnd;};
bool sub_0000000140753F60(Stream_140753F60*,unsigned int*); // 0x0000000140753F60
bool sub_0000000140A6B230(void*,unsigned long long*); // 0x0000000140A6B230
unsigned char*sub_0000000140A6AFF0(unsigned char*,unsigned int*); // 0x0000000140A6AFF0
unsigned int sub_0000000140A6B080(void*); // 0x0000000140A6B080
int sub_0000000140A6AE90(void*,int); // 0x0000000140A6AE90
void sub_0000000140A6C870(void*,unsigned int,void*); // 0x0000000140A6C870
using Skip_118E2B0=bool(*)(void*,unsigned int,void*);
union Size_118E2B0{unsigned int value;unsigned long long wide;unsigned int Low()const{unsigned int result;memcpy(&result,this,sizeof result);return result;}};
struct Input_118E2B0:Stream_140753F60{int total;int pad1C;unsigned int lastTag;bool legitimate;char pad25[3];int limit,afterLimit,totalLimit,warningLimit,depth,depthLimit;
 bool ReadSize(Size_118E2B0*out){if(pNext<pEnd&&*pNext<128){out->value=*pNext++;return true;}int available=(int)((unsigned long long)pEnd-(unsigned long long)pNext);if(available>=10||(pEnd>pNext&&(signed char)pEnd[-1]>=0)){new(&out->value)unsigned int;auto next=sub_0000000140A6AFF0(pNext,&out->value);if(!next)return false;pNext=next;return true;}new(&out->wide)unsigned long long;if(!sub_0000000140A6B230(this,&out->wide))return false;return true;}
 std::pair<unsigned int,bool>ReadTag(){if(pNext<pEnd&&(signed char)*pNext>0){lastTag=*pNext++;return {lastTag,true};}lastTag=sub_0000000140A6B080(this);return {lastTag,lastTag-1u<127u};}
 bool ExpectEnd(){if(pNext==pEnd&&(afterLimit!=0||total==limit)){lastTag=0;legitimate=true;return true;}return false;}
 void Pop(int old){pEnd+=afterLimit;limit=old;int closest=(std::min)(limit,totalLimit);if(closest<total){afterLimit=total-closest;pEnd-=afterLimit;}else afterLimit=0;legitimate=false;}
};
struct Message_118E2B0{void*pVtbl;void*unknown;unsigned int flags;int cached;unsigned int value;};
inline bool Parse_118E2B0(Message_118E2B0*p,Input_118E2B0*s){for(;;){auto tag=s->ReadTag();if(tag.second&&tag.first>>3==1&&tag.first==13){if(!sub_0000000140753F60(s,&p->value))return false;p->flags|=1;if(s->ExpectEnd())return true;continue;}if(tag.first==0||(tag.first&7)==4)return true;if(!reinterpret_cast<Skip_118E2B0>(sub_0000000140A6C870)(s,tag.first,&p->unknown))return false;}}
// Non-original little-endian32/64 size output home: explicit member lifetimes, Low reads initialized object-representation bytes, never an inactive union member.
// Non-original generated fixed32 submessage parser model. ReadSize slow path uses actual64-bit output proven by covered A6B230; fast array path writes32. PopLimit uses real std::min reference semantics. Canonical void Skip declaration retained with labelled observed AL-result ABI adaptation.
// 0x000000014118E2B0
bool sub_000000014118E2B0(Input_118E2B0*s,Message_118E2B0*p){Size_118E2B0 size;if(!s->ReadSize(&size))return false;if(++s->depth>s->depthLimit)return false;int old=sub_0000000140A6AE90(s,(int)size.Low());if(!Parse_118E2B0(p,s)||!s->legitimate)return false;s->Pop(old);if(s->depth>0)--s->depth;return true;}


