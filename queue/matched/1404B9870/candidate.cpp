// Registers the callbacks of two global tables (4 and 13 entries) by id.

struct Callback_1404B9870
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_1404B9870 g_0000000141955C40[4];   // 0x0000000141955C40
extern Callback_1404B9870 g_0000000141955C80[13];   // 0x0000000141955C80

void sub_000000014007AB40(int nId, bool (*pfnCallback)());   // 0x000000014007AB40

// 0x00000001404B9870
void sub_00000001404B9870()
{
    {
        Callback_1404B9870* pEntry = g_0000000141955C40;
        unsigned long long n = 4;
        while (n--)
        {
            sub_000000014007AB40(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    {
        Callback_1404B9870* pEntry = g_0000000141955C80;
        unsigned long long n = 13;
        while (n--)
        {
            sub_000000014007AB40(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
}
