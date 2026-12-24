typedef void (*PFNFree_1414B23B0)();

void free();   // 0x00000001414E8158

extern PFNFree_1414B23B0 g_0000000141C761F0;   // 0x0000000141C761F0

// Installs the handler, or the default one when none is given.
// 0x00000001414B6A50
void sub_00000001414B6A50(PFNFree_1414B23B0 pfnHandler)
{
    g_0000000141C761F0 = pfnHandler == nullptr ? free : pfnHandler;
}
