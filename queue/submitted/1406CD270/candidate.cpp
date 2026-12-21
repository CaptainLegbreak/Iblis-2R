struct Callback_140528150
{
    int nId;
    bool (*pfnCallback)();
};

extern Callback_140528150 g_0000000141A44E40[4];   // 0x0000000141A44E40
extern Callback_140528150 g_0000000141A44E80[13];   // 0x0000000141A44E80
extern Callback_140528150 g_0000000141A88E18[2];   // 0x0000000141A88E18
extern void* g_0000000141D709C0;   // 0x0000000141D709C0
extern void* g_0000000141EF6E28;   // 0x0000000141EF6E28

void sub_0000000140089B40(int nId, bool (*pfnCallback)());   // 0x0000000140089B40
void sub_0000000140089DC0(Callback_140528150* pTable, int nCount, int nMode);   // 0x0000000140089DC0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140160E40();   // 0x0000000140160E40
void sub_0000000140528150();   // 0x0000000140528150
void sub_0000000140655FD0();   // 0x0000000140655FD0
void sub_00000001406CEC80(int nMode);   // 0x00000001406CEC80
int PALETTE_LoadActPalette(unsigned char act);   // 0x00000001406D05C0

// 0x00000001406CD270
void sub_00000001406CD270_ResetCallbacks()
{
    sub_00000001406CEC80(1);
    g_0000000141D709C0 = nullptr;
    Callback_140528150* pEntry = g_0000000141A88E18;
    unsigned long long n = 2;
    while (n--)
    {
        sub_0000000140089B40(pEntry->nId, pEntry->pfnCallback);
        ++pEntry;
    }
    sub_0000000140655FD0();
    sub_0000000140528150();
    sub_0000000140089DC0(g_0000000141A44E80, 13, 2);
    sub_0000000140089DC0(g_0000000141A44E40, 4, 2);
    sub_0000000140160E40();
    PALETTE_LoadActPalette(0);
    g_0000000141EF6E28 = nullptr;
}
