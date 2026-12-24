#include <intrin.h>
// non-original: compiler barrier preserves observed empty-element destruction stores.
// non-original: volatile size preserves the observed per-element decrement stores after empty element destructors inline.

void sub_0000000140752EC0(void*,unsigned long long); // 0x0000000140752EC0
struct Array_1412DD190{void* pMap;void** pBlocks;unsigned long long nBlocks,nStart;unsigned long long nSize;void Clear(){unsigned long long n=nSize;if(n){do{nSize=n-1;_ReadWriteBarrier();n=nSize;}while(n);nStart=0;}}};
// 0x00000001412DD190
void sub_00000001412DD190(Array_1412DD190* pThis){pThis->Clear();unsigned long long n=pThis->nBlocks;while(n){void* p=pThis->pBlocks[--n];if(p)sub_0000000140752EC0(p,16);}if(pThis->pBlocks)sub_0000000140752EC0(pThis->pBlocks,pThis->nBlocks*8);void* p=pThis->pMap;pThis->pMap=nullptr;pThis->nBlocks=0;pThis->pBlocks=nullptr;sub_0000000140752EC0(p,16);}
