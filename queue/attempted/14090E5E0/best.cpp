extern const char g_0000000141717548[];   // 0x0000000141717548
extern const char g_000000014175C778[];   // 0x000000014175C778

struct Member_14090E5E0
{
    char data[0xB8];
};

struct Inner_14090E5E0 : Member_14090E5E0
{
    int nValue;                             // 0xB8
    unsigned char bFlag;                    // 0xBC
};

struct Object_14090E5E0
{
    const void* pVtbl;                      // 0x00
    Inner_14090E5E0 tInner;                 // 0x08
};

void sub_0000000140111C30(Member_14090E5E0* pObject, const Member_14090E5E0* pSource);   // 0x0000000140111C30

// Copy-constructs this object into pDest (copies the member at 0x08 and the fields at 0xC0 and 0xC4) and returns pDest.
// 0x000000014090E5E0
Object_14090E5E0* sub_000000014090E5E0(const Object_14090E5E0* pSource, Object_14090E5E0* pDest)
{
    pDest->pVtbl = g_0000000141717548;
    const Inner_14090E5E0* pInner = &pSource->tInner;
    sub_0000000140111C30(&pDest->tInner, pInner);
    pDest->tInner.nValue = pInner->nValue;
    pDest->tInner.bFlag = pInner->bFlag;
    pDest->pVtbl = g_000000014175C778;
    return pDest;
}
