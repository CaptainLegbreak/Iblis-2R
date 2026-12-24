#include <string.h>
struct String_140AB6270{unsigned long long nTag;union Payload {char a[24];struct Heap {char* p;unsigned int nLength;} h;} tData; String_140AB6270(String_140AB6270&&);};
void sub_0000000140B54510(String_140AB6270*,const char*,unsigned int); // 0x0000000140B54510
// 0x0000000140AB6270
String_140AB6270::String_140AB6270(String_140AB6270&& rOther)
{
 String_140AB6270* pThis=this;String_140AB6270* pOther=&rOther;
 unsigned long long nTag=pOther->nTag|1;pThis->tData.a[0]=0;pThis->tData.a[23]=23;pThis->nTag=nTag;
 if(pOther!=pThis){if(((pOther->nTag^pThis->nTag)&~1ull)!=0){if(pOther->nTag&1)sub_0000000140B54510(pThis,pOther->tData.a,23-(unsigned char)pOther->tData.a[23]);else sub_0000000140B54510(pThis,pOther->tData.h.p,pOther->tData.h.nLength);}else{pThis->nTag=pOther->nTag;pThis->tData=pOther->tData;pOther->nTag|=1;pOther->tData.a[0]=0;pOther->tData.a[23]=23;}}

}


