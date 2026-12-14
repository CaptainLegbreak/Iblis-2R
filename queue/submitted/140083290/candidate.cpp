// Registers one callback, then the callbacks of two global tables (2 entries each) by id.

struct Callback_0000000140083290
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_0000000140083290 g_00000001419D4370;   // 0x00000001419D4370
extern Callback_0000000140083290 g_00000001419D44F0[2];   // 0x00000001419D44F0
extern Callback_0000000140083290 g_00000001419D44A0[2];   // 0x00000001419D44A0

void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0

// 0x0000000140083290
void sub_0000000140083290()
{
    sub_0000000140089CE0(g_00000001419D4370.nId, g_00000001419D4370.pfnCallback);
    {
        Callback_0000000140083290* pEntry = g_00000001419D44F0;
        unsigned long long n = 2;
        while (n--)
        {
            sub_0000000140089CE0(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    {
        Callback_0000000140083290* pEntry = g_00000001419D44A0;
        unsigned long long n = 2;
        while (n--)
        {
            sub_0000000140089CE0(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
}
