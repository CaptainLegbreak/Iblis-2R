// Move constructor: takes the two owned pointers (leaving the source empty), copies the plain fields, moves the three members at +0x28, +0x70 and +0xB8 and copies the tail.

struct String_1400357E0
{
    void* pData;                            // 0x00
    char aUnk08[0x48 - 0x08];
};

struct Pair_140172870
{
    float fFirst;                           // 0x00
    float fSecond;                          // 0x04
};

struct Object_140172870
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    int nField10;                           // 0x10
    void* pField18;                         // 0x18
    int nField20;                           // 0x20
    String_1400357E0 tFirstMember;          // 0x28
    String_1400357E0 tSecondMember;         // 0x70
    String_1400357E0 tThirdMember;          // 0xB8
    Pair_140172870 tPair;                   // 0x100
    bool bField108;                         // 0x108
};

String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom);   // 0x0000000140172BD0

// 0x0000000140172870
Object_140172870* sub_0000000140172870(Object_140172870* pThis, Object_140172870* pOther)
{
    pThis->pFirst = pOther->pFirst;
    pThis->pSecond = pOther->pSecond;
    pOther->pFirst = nullptr;
    pOther->pSecond = nullptr;
    pThis->nField10 = pOther->nField10;
    pThis->pField18 = pOther->pField18;
    pThis->nField20 = pOther->nField20;
    sub_0000000140172BD0(&pThis->tFirstMember, &pOther->tFirstMember);
    sub_0000000140172BD0(&pThis->tSecondMember, &pOther->tSecondMember);
    sub_0000000140172BD0(&pThis->tThirdMember, &pOther->tThirdMember);
    pThis->tPair = pOther->tPair;
    pThis->bField108 = pOther->bField108;
    return pThis;
}
