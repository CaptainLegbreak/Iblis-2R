// The int at +0x34 of the entry 0x1401518E0 finds, 0 when there is none.

struct sub_00000001401518E0_Entry
{
    char _unk0x00[0x34];
    int nField34;                                    // +0x34
};

sub_00000001401518E0_Entry* sub_00000001401518E0(void* pObject);   // 0x00000001401518E0

// 0x00000001401936B0
int sub_00000001401936B0(void* pObject)
{
    if (sub_00000001401518E0_Entry* pEntry = sub_00000001401518E0(pObject))
    {
        return pEntry->nField34;
    }
    return 0;
}
