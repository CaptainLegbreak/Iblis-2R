typedef void (*PFNFree_1415409F0)();

void free();   // 0x000000014157AA04

extern PFNFree_1415409F0 g_0000000141D653F0;   // 0x0000000141D653F0

// Installs the handler, or the default one when none is given.
// 0x0000000141545090
void sub_0000000141545090(PFNFree_1415409F0 pfnHandler)
{
    g_0000000141D653F0 = pfnHandler == nullptr ? free : pfnHandler;
}
