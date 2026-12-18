// The int at +0xC of the entry 0x1401518E0 finds, 0 when there is none.

struct sub_00000001401518E0_Entry
{
    char _unk0x00[0xC];
    int nFieldC;                                    // +0xC
};

sub_00000001401518E0_Entry* sub_00000001401518E0(void* pObject);   // 0x00000001401518E0

// 0x0000000140193690
int sub_0000000140193690(void* pObject)
{
    if (sub_00000001401518E0_Entry* pEntry = sub_00000001401518E0(pObject))
    {
        return pEntry->nFieldC;
    }
    return 0;
}
