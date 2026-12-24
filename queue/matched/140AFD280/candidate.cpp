struct Owner_0000000140AFD280 { char pad0[0xCE0]; int nId; };
struct Unit_0000000140AFD280 { char pad0[0x68]; int nId; char pad6C[0x3A9 - 0x6C]; bool bMode; char pad3AA[0x3BD - 0x3AA]; bool bPending; };

// 0x0000000140AFD280
int sub_0000000140AFD280(Owner_0000000140AFD280* pOwner, Unit_0000000140AFD280* pUnit)
{
    if (pOwner->nId != pUnit->nId)
    {
        return 0;
    }
    if (pUnit->bPending)
    {
        if (pUnit->bMode != true)
        {
            pUnit->bMode = true;
        }
        pUnit->bPending = false;
    }
    return 1;
}
