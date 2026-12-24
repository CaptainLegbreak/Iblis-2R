struct sub_0000000140106CE0_Entry
{
    char _00[0x24];
    unsigned char nFlags;
    char _25[0x33];
    short n58;
};
struct sub_00000001403A8200_Owner
{
    char _000[0x106];
    unsigned char nContext;
};
struct sub_00000001403A8200_Ref
{
    int n0;
    int nId;
};

sub_0000000140106CE0_Entry* sub_00000001400C5F30(void* pContext, int nId);   // 0x00000001400C5F30
void UNITS_SetOverlay(void* pTarget, int nValue);   // 0x000000014023A360

// 0x00000001403A8200
void sub_00000001403A8200(sub_00000001403A8200_Owner* pOwner, sub_00000001403A8200_Ref* pRef, void* pTarget)
{
    int nId = !pRef ? -1 : pRef->nId;
    sub_0000000140106CE0_Entry* pEntry = sub_00000001400C5F30((void*)(unsigned long long)pOwner->nContext, nId);
    if (pEntry && pTarget && pEntry->n58 > 0)
        UNITS_SetOverlay(pTarget, pEntry->n58);
}
