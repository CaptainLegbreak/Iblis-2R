extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD5E0[];   // 0x00000001417BD5E0
void sub_00000001411B76C0(void* pDest, void* pSource);   // 0x00000001411B76C0
struct D2Object1410ECEC0Strc
{
    const void* pVTable;
    void* pOwner;
    char pMember[0x70];
    void* pExtra;
};

// Clone into caller-provided storage: base vtable, owner, the copied member and the extra pointer, then its own vtable.
// 0x00000001410ECEC0
D2Object1410ECEC0Strc* sub_00000001410ECEC0(D2Object1410ECEC0Strc* pSource, D2Object1410ECEC0Strc* pDest)
{
    *(const void* volatile*)&pDest->pVTable = (const void*)g_0000000141717548;
    pDest->pOwner = pSource->pOwner;
    sub_00000001411B76C0(pDest->pMember, pSource->pMember);
    pDest->pExtra = pSource->pExtra;
    *(const void* volatile*)&pDest->pVTable = (const void*)g_00000001417BD5E0;
    return pDest;
}
