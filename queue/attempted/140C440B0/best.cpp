void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void* sub_000000014008D6F0(void* pDest, const void* pSource);   // 0x000000014008D6F0
extern const void* const g_0000000141717548; // 0x0000000141717548
extern const void* const g_000000014178FA00; // 0x000000014178FA00

struct Obj_140C440B0 { const void* pVtbl; const char* pName; unsigned long long nNameLength; char pad18[0x18]; char aPayload[0x10]; };

// 0x0000000140C440B0
Obj_140C440B0* sub_0000000140C440B0(const Obj_140C440B0* pSrc, Obj_140C440B0* pDst)
{
    // non-original: the two vtable stores stand in for the base and derived copy constructors
    pDst->pVtbl = &g_0000000141717548;
    sub_000000014005CDA0(&pDst->pName, pSrc->pName, pSrc->nNameLength);
    sub_000000014008D6F0(pDst->aPayload, pSrc->aPayload);
    pDst->pVtbl = &g_000000014178FA00;
    return pDst;
}
