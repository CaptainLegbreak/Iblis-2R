struct Callback_1404B9870
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_1404B9870 g_0000000141955C40[4];   // 0x0000000141955C40
extern Callback_1404B9870 g_0000000141955C80[13];   // 0x0000000141955C80

void sub_000000014007AA80(int nId, bool (*pfnCallback)());   // 0x000000014007AA80
void sub_00000001405E66A0();   // 0x00000001405E66A0
void sub_00000001404B9870();   // 0x00000001404B9870

// Registers each callback of a table by id; level 0 and 1 also run the setup steps and register the two shared tables.
// 0x000000014007AC20
void sub_000000014007AC20(const void* pTable, int nCount, int nFlags)
{
    const Callback_1404B9870* pEntry = static_cast<const Callback_1404B9870*>(pTable);
    for (unsigned int i = 0; i < (unsigned int)nCount; ++i)
    {
        sub_000000014007AA80(pEntry->nId, pEntry->pfnCallback);
        ++pEntry;
    }
    switch (nFlags)
    {
    case 0:
        sub_00000001405E66A0();
    case 1:
        sub_00000001404B9870();
        sub_000000014007AC20(g_0000000141955C80, 13, 2);
        sub_000000014007AC20(g_0000000141955C40, 4, 2);
        break;
    }
}
