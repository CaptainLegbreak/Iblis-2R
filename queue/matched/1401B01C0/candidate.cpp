// Move constructor: takes the two owned pointers (leaving the source empty), copies the plain fields, moves the three members at +0x28, +0x70 and +0xB8 and copies the tail.

struct String_140035890
{
    void* pData;                            // 0x00
    char aUnk08[0x48 - 0x08];
};

struct Pair_1401B01C0
{
    float fFirst;                           // 0x00
    float fSecond;                          // 0x04
};

struct Object_1401B01C0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    int nField10;                           // 0x10
    void* pField18;                         // 0x18
    int nField20;                           // 0x20
    String_140035890 tFirstMember;          // 0x28
    String_140035890 tSecondMember;         // 0x70
    String_140035890 tThirdMember;          // 0xB8
    Pair_1401B01C0 tPair;                   // 0x100
    bool bField108;                         // 0x108
};

String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom);   // 0x00000001401B0520

// 0x00000001401B01C0
Object_1401B01C0* sub_00000001401B01C0(Object_1401B01C0* pThis, Object_1401B01C0* pOther)
{
    pThis->pFirst = pOther->pFirst;
    pThis->pSecond = pOther->pSecond;
    pOther->pFirst = nullptr;
    pOther->pSecond = nullptr;
    pThis->nField10 = pOther->nField10;
    pThis->pField18 = pOther->pField18;
    pThis->nField20 = pOther->nField20;
    sub_00000001401B0520(&pThis->tFirstMember, &pOther->tFirstMember);
    sub_00000001401B0520(&pThis->tSecondMember, &pOther->tSecondMember);
    sub_00000001401B0520(&pThis->tThirdMember, &pOther->tThirdMember);
    pThis->tPair = pOther->tPair;
    pThis->bField108 = pOther->bField108;
    return pThis;
}
