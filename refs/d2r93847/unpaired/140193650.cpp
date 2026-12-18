// The int at +0x4 of the entry 0x1401518E0 finds, 0 when there is none.

struct sub_00000001401518E0_Entry
{
    char _unk0x00[0x4];
    int nField4;                                    // +0x4
};

sub_00000001401518E0_Entry* sub_00000001401518E0(void* pObject);   // 0x00000001401518E0

// 0x0000000140193650
int sub_0000000140193650(void* pObject)
{
    if (sub_00000001401518E0_Entry* pEntry = sub_00000001401518E0(pObject))
    {
        return pEntry->nField4;
    }
    return 0;
}
