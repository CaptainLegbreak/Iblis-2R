// The pointer at +0x18 of the entry 0x14180CF10 finds for the key (passed by address).

struct sub_000000014180CF10_Entry
{
    char _unk0x00[0x18];
    void* pField18;                                  // +0x18
};

sub_000000014180CF10_Entry* sub_000000014180CF10(void* pObject, void** pKey);   // 0x000000014180CF10

// 0x000000014180D4A0
void* sub_000000014180D4A0(void* pObject, void* pKey)
{
    return sub_000000014180CF10(pObject, &pKey)->pField18;
}
