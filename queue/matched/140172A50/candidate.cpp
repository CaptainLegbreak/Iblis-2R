// Move constructor: takes the two owned pointers (leaving the source empty), copies the plain fields, moves the member at +0x28 and copies the tail.

struct String_1400357E0
{
    void* pData;                            // 0x00
    char aUnk08[0x48 - 0x08];
};

struct Pair_140172A50
{
    float fFirst;                           // 0x00
    float fSecond;                          // 0x04
};

struct Object_140172A50
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    int nField10;                           // 0x10
    void* pField18;                         // 0x18
    int nField20;                           // 0x20
    String_1400357E0 tMember;               // 0x28
    Pair_140172A50 tPair;                   // 0x70
    bool bField78;                          // 0x78
};

String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom);   // 0x0000000140172BD0

// 0x0000000140172A50
Object_140172A50* sub_0000000140172A50(Object_140172A50* pThis, Object_140172A50* pOther)
{
    pThis->pFirst = pOther->pFirst;
    pThis->pSecond = pOther->pSecond;
    pOther->pFirst = nullptr;
    pOther->pSecond = nullptr;
    pThis->nField10 = pOther->nField10;
    pThis->pField18 = pOther->pField18;
    pThis->nField20 = pOther->nField20;
    sub_0000000140172BD0(&pThis->tMember, &pOther->tMember);
    pThis->tPair = pOther->tPair;
    pThis->bField78 = pOther->bField78;
    return pThis;
}
