// MonsterMode.cpp: true when the record 0x140448400 returns has a non-zero value at +0x18.

struct sub_00000001404472D0_Record
{
    char _unk0x00[0x18];
    int nValue;                                      // +0x18
};

sub_00000001404472D0_Record* sub_0000000140448400(void* pArg);   // 0x0000000140448400

// 0x00000001404472D0
bool sub_00000001404472D0(void* pArg)
{
    sub_00000001404472D0_Record* pRecord = sub_0000000140448400(pArg);
    if (!pRecord)
    {
        return false;
    }

    return pRecord->nValue != 0;
}
