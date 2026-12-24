struct D2UnitStrc
{
    int nKind;                      // 0x00
};

struct Owner_140246230
{
    unsigned char aUnknown00[0x70];
    D2UnitStrc* pLink;          // 0x70
    unsigned char aUnknown78[0x47];
    unsigned char nLimit;           // 0xBF
};

int sub_00000001402817F0(D2UnitStrc* pLink);   // 0x00000001402817F0
int sub_000000014023C470(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2, int nCollisionMask);   // 0x000000014023C470

// Returns whether the link may be added: within the owner's limit, and not refused when both ends are of the paired kinds.
// 0x0000000140246230
int sub_0000000140246230(Owner_140246230* pOwner, D2UnitStrc* pLink)
{
    if ((unsigned int)sub_00000001402817F0(pOwner->pLink) > pOwner->nLimit)
        return 0;
    if (pLink && pLink->nKind == 0 && pOwner->pLink && pOwner->pLink->nKind == 2
        && sub_000000014023C470(pLink, pOwner->pLink, 0x804))
        return 0;
    return 1;
}
