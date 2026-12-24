// Unregisters one callback, then the callbacks of two global tables (2 entries each) by id, refreshing after each.

struct Callback_0000000140076790
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_0000000140076790 g_00000001418E5390;   // 0x00000001418E5390
extern Callback_0000000140076790 g_00000001418E5510[2];   // 0x00000001418E5510
extern Callback_0000000140076790 g_00000001418E54C0[2];   // 0x00000001418E54C0

struct Callback_1404B9870;
extern Callback_1404B9870 g_0000000141955C80[13];   // 0x0000000141955C80
extern Callback_1404B9870 g_0000000141955C40[4];   // 0x0000000141955C40

void sub_000000014007AA80(int nId, bool (*pfnCallback)());   // 0x000000014007AA80
void sub_00000001405E66A0();   // 0x00000001405E66A0
void sub_00000001404B9870();   // 0x00000001404B9870
void sub_000000014007AC20(const void* pTable, int nCount, int nFlags);   // 0x000000014007AC20

inline void Refresh_140076810()
{
    sub_00000001405E66A0();
    sub_00000001404B9870();
    sub_000000014007AC20(g_0000000141955C80, 13, 2);
    sub_000000014007AC20(g_0000000141955C40, 4, 2);
}

// 0x0000000140076810
void sub_0000000140076810()
{
    sub_000000014007AA80(g_00000001418E5390.nId, g_00000001418E5390.pfnCallback);
    Refresh_140076810();
    {
        Callback_0000000140076790* pEntry = g_00000001418E5510;
        unsigned long long n = 2;
        while (n--)
        {
            sub_000000014007AA80(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    Refresh_140076810();
    {
        Callback_0000000140076790* pEntry = g_00000001418E54C0;
        unsigned long long n = 2;
        while (n--)
        {
            sub_000000014007AA80(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    Refresh_140076810();
}
