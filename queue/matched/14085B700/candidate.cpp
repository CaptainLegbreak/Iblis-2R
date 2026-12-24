#include <new>
using U64=unsigned long long;
struct Value_88AEA0{U64 a,b,c;};struct Map_88AEA0;
Value_88AEA0* sub_0000000140819AA0(Map_88AEA0*,const int*); // 0x0000000140819AA0
struct Array_1404AF730{void**pData;U64 nCount;U64 nCapacity:63;U64 bNotOwned:1;};
void sub_00000001404AF260(Array_1404AF730*,U64); // 0x00000001404AF260
// non-original shared physical layout adaptation of verified mapped-value24B and pointer-array24B.
struct Object_8CCC00{char prefix[0x90];};struct Range_8CCC00{void**first,**last;};
static inline void Push_8CCC00(Array_1404AF730*a,void*const&value){U64 index=static_cast<U64>((reinterpret_cast<long long>(&value)-reinterpret_cast<long long>(a->pData))>>3);if(a->nCount==a->nCapacity)sub_00000001404AF260(a,a->nCapacity+1);void**destination=a->pData+a->nCount;void**source=index<a->nCount?a->pData+index:const_cast<void**>(&value);new(destination)void*(*source);++a->nCount;}
// 0x000000014085B700
Object_8CCC00* sub_000000014085B700(Object_8CCC00*self,int key,const Range_8CCC00*range){auto last=range->last;auto first=range->first;key=12;auto array=reinterpret_cast<Array_1404AF730*>(sub_0000000140819AA0(reinterpret_cast<Map_88AEA0*>(reinterpret_cast<char*>(self)+0x90),&key));for(;first!=last;++first)Push_8CCC00(array,*first);return self;}
