struct Unit;
Unit* sub_000000014006DD30(int, int);   // 0x000000014006DD30
bool sub_000000014016CA80(int id);   // 0x000000014016CA80
bool sub_0000000140167010(void* pTable, unsigned long long nKey);   // 0x0000000140167010
int sub_000000014016E920(void* pTable, unsigned long long nKey);   // 0x000000014016E920
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC

// Gives the unit stored under this key, or the default one when the key is absent.
// 0x000000014016B260
Unit* sub_000000014016B260()
{
    void* pTable = g_0000000141EF6918;
    const unsigned long long nKey = 0x8D4D18A675312BD4ull;
    if (sub_0000000140167010(pTable, nKey))
    {
        int nId = sub_000000014016E920(pTable, nKey);
        if (sub_000000014016CA80(nId))
        {
            return 0;
        }
        return sub_000000014006DD30(nId, 0);
    }
    return sub_0000000140073B10(g_0000000141EBE5EC);
}
