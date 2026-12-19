#include <new>
using U64=unsigned long long;
struct Value_88AEA0{U64 a,b,c;};struct Map_88AEA0;
Value_88AEA0* sub_000000014088AEA0(Map_88AEA0*,const int*); // 0x000000014088AEA0
struct Array_14051DA60{void**pData;U64 nCount;U64 nCapacity:63;U64 bNotOwned:1;};
void sub_000000014051D590(Array_14051DA60*,U64); // 0x000000014051D590
// non-original shared physical layout adaptation of verified mapped-value24B and pointer-array24B.
struct Object_8CCC00{char prefix[0x90];};struct Range_8CCC00{void**first,**last;};
static inline void Push_8CCC00(Array_14051DA60*a,void*const&value){U64 index=static_cast<U64>((reinterpret_cast<long long>(&value)-reinterpret_cast<long long>(a->pData))>>3);if(a->nCount==a->nCapacity)sub_000000014051D590(a,a->nCapacity+1);void**destination=a->pData+a->nCount;void**source=index<a->nCount?a->pData+index:const_cast<void**>(&value);new(destination)void*(*source);++a->nCount;}
// 0x00000001408CCC00
Object_8CCC00* sub_00000001408CCC00(Object_8CCC00*self,int key,const Range_8CCC00*range){auto last=range->last;auto first=range->first;key=12;auto array=reinterpret_cast<Array_14051DA60*>(sub_000000014088AEA0(reinterpret_cast<Map_88AEA0*>(reinterpret_cast<char*>(self)+0x90),&key));for(;first!=last;++first)Push_8CCC00(array,*first);return self;}
