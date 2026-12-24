struct sub_00000001409732F0_Alloc { void* a; void* b; void (*pfnFree)(sub_00000001409732F0_Alloc* pAlloc, void* p); };
struct sub_00000001409732F0_Buf { void* pData; int nSize; char pad[0x1C]; void* pEnd; sub_00000001409732F0_Alloc* pAlloc; };

// 0x00000001409732F0
void sub_00000001409732F0(sub_00000001409732F0_Buf* pThis)
{
    void* pData = pThis->pData;
    sub_00000001409732F0_Alloc* pAlloc = pThis->pAlloc;
    if (pData)
        pAlloc->pfnFree(pAlloc, pData);
    pThis->nSize = 0;
    pThis->pData = 0;
    pThis->pEnd = 0;
}
