struct sub_0000000140106CE0_Key
{
    int nType;
    int nId;
};

struct sub_0000000140106CE0_Entry
{
    char _00[0x24];
    unsigned char nFlags;
};

sub_0000000140106CE0_Entry* sub_00000001400C5F30(void* pContext, int nId);   // 0x00000001400C5F30

// 0x0000000140106CE0
int sub_0000000140106CE0(void* pContext, sub_0000000140106CE0_Key* pKey)
{
    if (pKey && pKey->nType == 3)
    {
        sub_0000000140106CE0_Entry* pEntry = sub_00000001400C5F30(pContext, pKey->nId);
        if (pEntry && (pEntry->nFlags & 0x10))
        {
            return 1;
        }
    }

    return 0;
}
