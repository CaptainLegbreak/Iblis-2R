struct sub_00000001409E5F00_Alloc { void* a; void* b; void (*pfnFree)(sub_00000001409E5F00_Alloc* pAlloc, void* p); };
struct sub_00000001409E5F00_Buf { void* pData; int nSize; char pad[0x1C]; void* pEnd; sub_00000001409E5F00_Alloc* pAlloc; };

// 0x00000001409E5F00
void sub_00000001409E5F00(sub_00000001409E5F00_Buf* pThis)
{
    void* pData = pThis->pData;
    sub_00000001409E5F00_Alloc* pAlloc = pThis->pAlloc;
    if (pData)
        pAlloc->pfnFree(pAlloc, pData);
    pThis->nSize = 0;
    pThis->pData = 0;
    pThis->pEnd = 0;
}
