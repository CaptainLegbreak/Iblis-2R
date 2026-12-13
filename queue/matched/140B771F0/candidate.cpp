struct Owner_0000000140B771F0 { char pad0[0xCE0]; int nId; };
struct Unit_0000000140B771F0 { char pad0[0x68]; int nId; char pad6C[0x3A9 - 0x6C]; bool bMode; char pad3AA[0x3BD - 0x3AA]; bool bPending; };

// 0x0000000140B771F0
int sub_0000000140B771F0(Owner_0000000140B771F0* pOwner, Unit_0000000140B771F0* pUnit)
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
