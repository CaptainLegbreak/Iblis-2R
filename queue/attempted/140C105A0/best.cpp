void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void* sub_000000014008D6F0(void* pDest, const void* pSource);   // 0x000000014008D6F0
extern const void* const g_0000000141717548; // 0x0000000141717548
extern const void* const g_000000014178C838; // 0x000000014178C838

struct Obj_140C105A0 { const void* pVtbl; char aPayload[0x28]; void* pNameField; const char* pName; unsigned long long nNameLength; };

// 0x0000000140C105A0
Obj_140C105A0* sub_0000000140C105A0(const Obj_140C105A0* pSrc, Obj_140C105A0* pDst)
{
    // non-original: the two vtable stores stand in for the base and derived copy constructors
    pDst->pVtbl = &g_0000000141717548;
    sub_000000014008D6F0(pDst->aPayload, pSrc->aPayload);
    sub_000000014005CDA0(&pDst->pNameField, pSrc->pName, pSrc->nNameLength);
    pDst->pVtbl = &g_000000014178C838;
    return pDst;
}
