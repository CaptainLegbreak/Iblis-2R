// Registers one callback, then the callbacks of two global tables (2 entries each) by id.

struct Callback_0000000140076790
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_0000000140076790 g_00000001418E5390;   // 0x00000001418E5390
extern Callback_0000000140076790 g_00000001418E5510[2];   // 0x00000001418E5510
extern Callback_0000000140076790 g_00000001418E54C0[2];   // 0x00000001418E54C0

void sub_000000014007AB40(int nId, bool (*pfnCallback)());   // 0x000000014007AB40

// 0x0000000140076790
void sub_0000000140076790()
{
    sub_000000014007AB40(g_00000001418E5390.nId, g_00000001418E5390.pfnCallback);
    {
        Callback_0000000140076790* pEntry = g_00000001418E5510;
        unsigned long long n = 2;
        while (n--)
        {
            sub_000000014007AB40(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    {
        Callback_0000000140076790* pEntry = g_00000001418E54C0;
        unsigned long long n = 2;
        while (n--)
        {
            sub_000000014007AB40(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
}
