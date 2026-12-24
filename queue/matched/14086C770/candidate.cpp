#include <cstring>

struct Buffer_14086C770 { void* vtbl; void* pData; unsigned int nSize; };

// 0x000000014086C770
void sub_000000014086C770(const Buffer_14086C770* pThis, Buffer_14086C770** ppDest)
{
    memcpy((*ppDest)->pData, pThis->pData, pThis->nSize);
}
