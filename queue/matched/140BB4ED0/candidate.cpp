#include <new>
#include <utility>
struct String_140079DF0{char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;char aBuffer[16];String_140079DF0(String_140079DF0&&);}; // 0x000000014005D040
void sub_0000000140079DF0(String_140079DF0* self,String_140079DF0* other);   // 0x0000000140079DF0
struct Optional_140B90100;
void sub_0000000140B90100(Optional_140B90100*); // 0x0000000140B90100
struct Pair_140BB4ED0{String_140079DF0 first,second;bool bHasValue;};
// 0x0000000140BB4ED0
void sub_0000000140BB4ED0(Pair_140BB4ED0* pThis,Pair_140BB4ED0* pOther)
{
 if(pThis->bHasValue && pOther->bHasValue){sub_0000000140079DF0(&pThis->first, &pOther->first);sub_0000000140079DF0(&pThis->second, &pOther->second);}
 else if(pThis->bHasValue){new(&pOther->first)String_140079DF0(std::move(pThis->first));new(&pOther->second)String_140079DF0(std::move(pThis->second));pOther->bHasValue=true;sub_0000000140B90100((Optional_140B90100*)pThis);}
 else if(pOther->bHasValue){new(&pThis->first)String_140079DF0(std::move(pOther->first));new(&pThis->second)String_140079DF0(std::move(pOther->second));pThis->bHasValue=true;sub_0000000140B90100((Optional_140B90100*)pOther);}
}
