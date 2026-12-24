
#include <intrin.h>
struct Ref_140E78130{char unknown0[0x88];long volatile nUses,nWeaks;};
struct Owner_140E78130{char unknown0[0x1D8];Ref_140E78130*** ppPages;};
struct Input_140E78130{int* pIds;unsigned int nCount;};
// 0x0000000140E78130
void sub_0000000140E78130(Owner_140E78130* p,Input_140E78130* ids){unsigned int count=ids->nCount;for(unsigned int i=0;i<count;){unsigned int next=i+1;int id=ids->pIds[i];while(next<count&&ids->pIds[next]==id)++next;unsigned int n=next-i;if(id>=0){unsigned long long index=static_cast<unsigned int>(id);auto slot=&p->ppPages[index>>9][index&511];if(*slot){_InterlockedExchangeAdd(&(*slot)->nUses,n);_InterlockedExchangeAdd(&(*slot)->nWeaks,n);}}i=next;}}
