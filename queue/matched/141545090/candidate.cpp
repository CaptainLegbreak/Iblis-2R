typedef void (*PFN141545090)();

void sub_000000014157AA04();   // 0x000000014157AA04

extern PFN141545090 g_0000000141D653F0;   // 0x0000000141D653F0

// Installs the handler, or the default one when none is given.
// 0x0000000141545090
void sub_0000000141545090(PFN141545090 pfnHandler)
{
    g_0000000141D653F0 = pfnHandler == nullptr ? sub_000000014157AA04 : pfnHandler;
}
