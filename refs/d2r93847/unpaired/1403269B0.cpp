// The int at +0x34 of the record 0x14032C200 returns.

struct sub_000000014032C200_Record
{
    char _unk0x00[0x34];
    int nField34;                                    // +0x34
};

sub_000000014032C200_Record* sub_000000014032C200(void* pObject);   // 0x000000014032C200

// 0x00000001403269B0
int sub_00000001403269B0(void* pObject)
{
    return sub_000000014032C200(pObject)->nField34;
}
