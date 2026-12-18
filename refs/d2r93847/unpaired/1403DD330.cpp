// The int at +0x24 of the record 0x14032C360 returns.

struct sub_000000014032C360_Record
{
    char _unk0x00[0x24];
    int nField24;                                    // +0x24
};

sub_000000014032C360_Record* sub_000000014032C360(void* pObject);   // 0x000000014032C360

// 0x00000001403DD330
int sub_00000001403DD330(void* pObject)
{
    return sub_000000014032C360(pObject)->nField24;
}
