
#include <string.h>
struct String_140035890{char* pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
struct Object_1406C60D0{char unknown0[0xE80];String_140035890 strings[(0x3594-0xE80)/40];char gap[0x3594-0xE80-((0x3594-0xE80)/40)*40];int nCount;};
// non-original: reconstructed inline string compare until the original shared accessor is identified.
inline int Compare_1406C60D0(const String_140035890& s,const char* pText,unsigned long long nText){unsigned long long n=s.nSize;if(nText<n)n=nText;int result=n?memcmp(s.pData,pText,n):0;if(result)return result;return static_cast<int>(s.nSize)-static_cast<int>(nText);}
// 0x00000001406C60D0
int sub_00000001406C60D0(Object_1406C60D0* p,const String_140035890* text){int count=p->nCount;int index=0;if(count>0){const char* pText=text->pData;const auto nText=text->nSize;const long long nLimit=count;for(long long i=0;i<nLimit;++index,++i){if(Compare_1406C60D0(p->strings[i],pText,nText)==0)return index;}}return -1;}
