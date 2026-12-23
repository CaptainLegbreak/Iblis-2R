#include <new>
#include <utility>
struct Payload_140C2D9A0{char* pData;unsigned long long nSize;unsigned long long nCapacity:63;unsigned long long bNotOwned:1;char aBuffer[16];Payload_140C2D9A0(Payload_140C2D9A0&&);}; // 0x000000014005D060
void sub_0000000140088C40(Payload_140C2D9A0*,Payload_140C2D9A0*); // 0x0000000140088C40
struct Optional_140C0ADD0;
void sub_0000000140C0ADD0(Optional_140C0ADD0*); // 0x0000000140C0ADD0
struct Pair_140C2FE30{Payload_140C2D9A0 first,second;bool bHasValue;};
// 0x0000000140C2FE30
void sub_0000000140C2FE30(Pair_140C2FE30* pThis,Pair_140C2FE30* pOther)
{
 if(pThis->bHasValue && pOther->bHasValue){sub_0000000140088C40(&pThis->first,&pOther->first);sub_0000000140088C40(&pThis->second,&pOther->second);}
 else if(pThis->bHasValue){new(&pOther->first)Payload_140C2D9A0(std::move(pThis->first));new(&pOther->second)Payload_140C2D9A0(std::move(pThis->second));pOther->bHasValue=true;sub_0000000140C0ADD0((Optional_140C0ADD0*)pThis);}
 else if(pOther->bHasValue){new(&pThis->first)Payload_140C2D9A0(std::move(pOther->first));new(&pThis->second)Payload_140C2D9A0(std::move(pOther->second));pThis->bHasValue=true;sub_0000000140C0ADD0((Optional_140C0ADD0*)pOther);}
}
