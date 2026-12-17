#include <intrin.h>
// non-original: compiler barrier preserves observed empty-element destruction stores.
// non-original: volatile size preserves the observed per-element decrement stores after empty element destructors inline.

void sub_00000001407C3A90(void*,unsigned long long); // 0x00000001407C3A90
struct Array_14136BB50{void* pMap;void** pBlocks;unsigned long long nBlocks,nStart;unsigned long long nSize;void Clear(){unsigned long long n=nSize;if(n){do{nSize=n-1;_ReadWriteBarrier();n=nSize;}while(n);nStart=0;}}};
// 0x000000014136BB50
void sub_000000014136BB50(Array_14136BB50* pThis){pThis->Clear();unsigned long long n=pThis->nBlocks;while(n){void* p=pThis->pBlocks[--n];if(p)sub_00000001407C3A90(p,16);}if(pThis->pBlocks)sub_00000001407C3A90(pThis->pBlocks,pThis->nBlocks*8);void* p=pThis->pMap;pThis->pMap=nullptr;pThis->nBlocks=0;pThis->pBlocks=nullptr;sub_00000001407C3A90(p,16);}
