typedef void (*PFN1415450B0)();

void sub_0000000141585E48();   // 0x0000000141585E48

extern PFN1415450B0 g_0000000141D653F8;   // 0x0000000141D653F8

// Installs the handler, or the default one when none is given.
// 0x00000001415450B0
void sub_00000001415450B0(PFN1415450B0 pfnHandler)
{
    g_0000000141D653F8 = pfnHandler == nullptr ? sub_0000000141585E48 : pfnHandler;
}
