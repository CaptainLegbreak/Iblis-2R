extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417A2FE0[];   // 0x00000001417A2FE0
void sub_0000000140D65040(void* pTarget, const void* pSource);   // 0x0000000140D65040

struct Object_0000000140D64EC0 { const void* const* pVtable; void* pOwner; char aValue[8]; };

// 0x0000000140D64EC0
Object_0000000140D64EC0* sub_0000000140D64EC0(const Object_0000000140D64EC0* pThis, Object_0000000140D64EC0* pCopy)
{
    pCopy->pVtable = g_0000000141717548;
    pCopy->pOwner = pThis->pOwner;
    sub_0000000140D65040(pCopy->aValue, pThis->aValue);
    pCopy->pVtable = g_00000001417A2FE0;
    return pCopy;
}
