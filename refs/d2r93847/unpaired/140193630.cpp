// The int at +0x40 of the entry 0x1401518E0 finds, 0 when there is none.

struct sub_00000001401518E0_Entry
{
    char _unk0x00[0x40];
    int nField40;                                    // +0x40
};

sub_00000001401518E0_Entry* sub_00000001401518E0(void* pObject);   // 0x00000001401518E0

// 0x0000000140193630
int sub_0000000140193630(void* pObject)
{
    if (sub_00000001401518E0_Entry* pEntry = sub_00000001401518E0(pObject))
    {
        return pEntry->nField40;
    }
    return 0;
}
