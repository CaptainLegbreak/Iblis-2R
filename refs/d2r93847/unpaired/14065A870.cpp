struct sub_000000014065A870_Entry
{
    char _unk0x00[0x51];
    bool bEnabled;                                   // +0x51
};

sub_000000014065A870_Entry* sub_0000000140846170(void* pArg);   // 0x0000000140846170
// iblis: differs the result is a pointer: it is tested as rax and dereferenced
extern char g_0000000141D42DD0[];   // 0x0000000141D42DD0

// 0x000000014065A870
bool sub_000000014065A870()
{
    sub_000000014065A870_Entry* pEntry = sub_0000000140846170(g_0000000141D42DD0);
    return pEntry && pEntry->bEnabled;
}
