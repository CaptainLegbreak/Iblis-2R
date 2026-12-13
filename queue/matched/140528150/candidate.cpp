// Registers the callbacks of two global tables (4 and 13 entries) by id.

struct Callback_140528150
{
    int nId;                                    // 0x00
    bool (*pfnCallback)();                      // 0x08
};

extern Callback_140528150 g_0000000141A44E40[4];   // 0x0000000141A44E40
extern Callback_140528150 g_0000000141A44E80[13];   // 0x0000000141A44E80

void sub_0000000140089CE0(int nId, bool (*pfnCallback)());   // 0x0000000140089CE0

// 0x0000000140528150
void sub_0000000140528150()
{
    {
        Callback_140528150* pEntry = g_0000000141A44E40;
        unsigned long long n = 4;
        while (n--)
        {
            sub_0000000140089CE0(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
    {
        Callback_140528150* pEntry = g_0000000141A44E80;
        unsigned long long n = 13;
        while (n--)
        {
            sub_0000000140089CE0(pEntry->nId, pEntry->pfnCallback);
            ++pEntry;
        }
    }
}
