struct Callback_1404B9870
{
    int nId;
    bool (*pfnCallback)();
};

extern Callback_1404B9870 g_0000000141955C40[4];   // 0x0000000141955C40
extern Callback_1404B9870 g_0000000141955C80[13];   // 0x0000000141955C80
extern Callback_1404B9870 g_0000000141999C40[2];   // 0x0000000141999C40
extern void* g_0000000141C817B8;   // 0x0000000141C817B8
extern void* g_0000000141E07BC0;   // 0x0000000141E07BC0

void sub_000000014007AA80(int nId, bool (*pfnCallback)());   // 0x000000014007AA80
void sub_000000014007AC20(Callback_1404B9870* pTable, int nCount, int nMode);   // 0x000000014007AC20
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140134C50();   // 0x0000000140134C50
void sub_00000001404B9870();   // 0x00000001404B9870
void sub_00000001405E66A0();   // 0x00000001405E66A0
void sub_000000014065F0E0(int nMode);   // 0x000000014065F0E0
int PALETTE_LoadActPalette(unsigned char act);   // 0x0000000140660A20

// 0x000000014065D850
void sub_000000014065D850_ResetCallbacks()
{
    sub_000000014065F0E0(1);
    g_0000000141C817B8 = nullptr;
    Callback_1404B9870* pEntry = g_0000000141999C40;
    unsigned long long n = 2;
    while (n--)
    {
        sub_000000014007AA80(pEntry->nId, pEntry->pfnCallback);
        ++pEntry;
    }
    sub_00000001405E66A0();
    sub_00000001404B9870();
    sub_000000014007AC20(g_0000000141955C80, 13, 2);
    sub_000000014007AC20(g_0000000141955C40, 4, 2);
    sub_0000000140134C50();
    PALETTE_LoadActPalette(0);
    g_0000000141E07BC0 = nullptr;
}
