// D2Client inventory item manager: whether the entry 0x14015F090 returns has its pointer at +0x20 set.

struct sub_000000014015F090_Entry
{
    char _unk0x00[0x20];
    void* pField20;                                  // +0x20
};

sub_000000014015F090_Entry* sub_000000014015F090(void* pObject);   // 0x000000014015F090

// 0x000000014015F2C0
bool sub_000000014015F2C0(void* pObject)
{
    return sub_000000014015F090(pObject)->pField20 != nullptr;
}
