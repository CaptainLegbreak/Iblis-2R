struct sub_0000000140127A60_Entry
{
    char _00[0x24];
    unsigned char nFlags;
    char _25[0x33];
    short n58;
};
struct sub_0000000140400830_Owner
{
    char _000[0x106];
    unsigned char nContext;
};
struct sub_0000000140400830_Ref
{
    int n0;
    int nId;
};

sub_0000000140127A60_Entry* sub_00000001400DD730(void* pContext, int nId);   // 0x00000001400DD730
void sub_0000000140281300(void* pTarget, int nValue);   // 0x0000000140281300

// 0x0000000140400830
void sub_0000000140400830(sub_0000000140400830_Owner* pOwner, sub_0000000140400830_Ref* pRef, void* pTarget)
{
    int nId = !pRef ? -1 : pRef->nId;
    sub_0000000140127A60_Entry* pEntry = sub_00000001400DD730((void*)(unsigned long long)pOwner->nContext, nId);
    if (pEntry && pTarget && pEntry->n58 > 0)
        sub_0000000140281300(pTarget, pEntry->n58);
}
