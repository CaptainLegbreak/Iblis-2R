#include <intrin.h>
extern long volatile g_0000000141EBB248; // 0x0000000141EBB248
extern const char g_00000001417B9EA8[]; // 0x00000001417B9EA8
inline int GetTypeId_140FD9A10(){static int nId=_InterlockedExchangeAdd(&g_0000000141EBB248,1);return nId;}
struct Object_140FD9A10{const void* pVtbl;int volatile n08,n0C;int nTypeId;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;int n50;Object_140FD9A10();};
// 0x0000000140FD9A10
Object_140FD9A10::Object_140FD9A10(){Object_140FD9A10* pThis=this;int nTypeId=GetTypeId_140FD9A10();pThis->n08=0;pThis->n0C=0;pThis->nTypeId=nTypeId;pThis->pVtbl=g_00000001417B9EA8;pThis->p18=nullptr;pThis->p20=nullptr;pThis->p28=nullptr;pThis->p30=nullptr;pThis->p38=nullptr;pThis->p40=nullptr;pThis->p48=nullptr;pThis->n50=0;}


