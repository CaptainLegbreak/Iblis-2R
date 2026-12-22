// Move constructor: takes the two owned pointers (leaving the source empty), copies the plain fields, moves the member at +0x28 and copies the tail.

struct String_140035890
{
    void* pData;                            // 0x00
    char aUnk08[0x48 - 0x08];
};

struct Pair_1401B03A0
{
    float fFirst;                           // 0x00
    float fSecond;                          // 0x04
};

struct Object_1401B03A0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    int nField10;                           // 0x10
    void* pField18;                         // 0x18
    int nField20;                           // 0x20
    String_140035890 tMember;               // 0x28
    Pair_1401B03A0 tPair;                   // 0x70
    bool bField78;                          // 0x78
};

String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom);   // 0x00000001401B0520

// 0x00000001401B03A0
Object_1401B03A0* sub_00000001401B03A0(Object_1401B03A0* pThis, Object_1401B03A0* pOther)
{
    pThis->pFirst = pOther->pFirst;
    pThis->pSecond = pOther->pSecond;
    pOther->pFirst = nullptr;
    pOther->pSecond = nullptr;
    pThis->nField10 = pOther->nField10;
    pThis->pField18 = pOther->pField18;
    pThis->nField20 = pOther->nField20;
    sub_00000001401B0520(&pThis->tMember, &pOther->tMember);
    pThis->tPair = pOther->tPair;
    pThis->bField78 = pOther->bField78;
    return pThis;
}
