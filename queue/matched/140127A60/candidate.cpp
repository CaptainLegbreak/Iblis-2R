struct sub_0000000140127A60_Key
{
    int nType;
    int nId;
};

struct sub_0000000140127A60_Entry
{
    char _00[0x24];
    unsigned char nFlags;
};

sub_0000000140127A60_Entry* sub_00000001400DD730(void* pContext, int nId);   // 0x00000001400DD730

// 0x0000000140127A60
int sub_0000000140127A60(void* pContext, sub_0000000140127A60_Key* pKey)
{
    if (pKey && pKey->nType == 3)
    {
        sub_0000000140127A60_Entry* pEntry = sub_00000001400DD730(pContext, pKey->nId);
        if (pEntry && (pEntry->nFlags & 0x10))
        {
            return 1;
        }
    }

    return 0;
}
