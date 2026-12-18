// The int at +0x38 of the entry 0x1401518E0 returns, 0 when there is none.

struct sub_00000001401518E0_Entry
{
    char _unk0x00[0x38];
    int nField38;                                    // +0x38
};

sub_00000001401518E0_Entry* sub_00000001401518E0(void* pObject);   // 0x00000001401518E0

// 0x00000001401936D0
int sub_00000001401936D0(void* pObject)
{
    if (sub_00000001401518E0_Entry* pEntry = sub_00000001401518E0(pObject))
    {
        return pEntry->nField38;
    }
    return 0;
}
