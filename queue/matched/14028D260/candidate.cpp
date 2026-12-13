struct Link_14028D260
{
    int nKind;                      // 0x00
};

struct Owner_14028D260
{
    unsigned char aUnknown00[0x70];
    Link_14028D260* pLink;          // 0x70
    unsigned char aUnknown78[0x47];
    unsigned char nLimit;           // 0xBF
};

int sub_00000001402CACE0(Link_14028D260* pLink);   // 0x00000001402CACE0
int sub_0000000140283410(Link_14028D260* pFirst, Link_14028D260* pSecond, int nMask);   // 0x0000000140283410

// Returns whether the link may be added: within the owner's limit, and not refused when both ends are of the paired kinds.
// 0x000000014028D260
int sub_000000014028D260(Owner_14028D260* pOwner, Link_14028D260* pLink)
{
    if ((unsigned int)sub_00000001402CACE0(pOwner->pLink) > pOwner->nLimit)
        return 0;
    if (pLink && pLink->nKind == 0 && pOwner->pLink && pOwner->pLink->nKind == 2
        && sub_0000000140283410(pLink, pOwner->pLink, 0x804))
        return 0;
    return 1;
}
