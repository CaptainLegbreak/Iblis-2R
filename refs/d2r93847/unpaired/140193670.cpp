// The int at +0x8 of the entry 0x1401518E0 finds, 0 when there is none.

struct sub_00000001401518E0_Entry
{
    char _unk0x00[0x8];
    int nField8;                                    // +0x8
};

sub_00000001401518E0_Entry* sub_00000001401518E0(void* pObject);   // 0x00000001401518E0

// 0x0000000140193670
int sub_0000000140193670(void* pObject)
{
    if (sub_00000001401518E0_Entry* pEntry = sub_00000001401518E0(pObject))
    {
        return pEntry->nField8;
    }
    return 0;
}
