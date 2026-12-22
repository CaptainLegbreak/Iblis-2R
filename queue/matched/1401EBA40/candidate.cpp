struct Unit;
struct Unit_14027D6D0;
struct Storage;

struct Widget
{
    char _unk0x000[0x168];
    Widget* selected;                                // +0x168
    Widget* pSelected0x170;                          // +0x170
};

bool sub_00000001401EA0F0(Widget* root);             // 0x00000001401EA0F0
bool sub_00000001401EBB30(Widget* root);             // 0x00000001401EBB30
void sub_00000001401EA160(Widget* root, Unit* pPlayer);   // 0x00000001401EA160
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
long long sub_0000000140285C60(Storage* storage);   // 0x0000000140285C60
int sub_0000000140285710();   // 0x0000000140285710

// The bank panel's page numbers, kept in the widget's two selection slots.
struct BankPages_1401EBA40
{
    char _unk0x000[0x168];
    unsigned long long nPage;                        // +0x168
    unsigned long long nSharedPage;                  // +0x170
};

// Moves the bank panel to the next or previous page, wrapping around when asked, and refreshes it on a change.
// 0x00000001401EBA40
// non-original: __restrict, gives the original's order of loads and stores
void sub_00000001401EBA40(Widget* __restrict root, bool bNext, bool bWrap)
{
    if (sub_00000001401EA0F0(root) != true)
        return;
    unsigned long long nCount;
    if (sub_00000001401EBB30(root))
        nCount = sub_0000000140285C60((Storage*)sub_000000014027D6D0((Unit_14027D6D0*)sub_0000000140073B10(g_PlayerIndex)));
    else
    {
        sub_0000000140073B10(g_PlayerIndex);
        nCount = (unsigned int)sub_0000000140285710();
    }
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nLast { unsigned long long value; };
    Holder_nLast t_nLast;
    t_nLast.value = nCount - 1; unsigned long long& nLast = t_nLast.value;
    BankPages_1401EBA40* pPages = (BankPages_1401EBA40*)root;
    unsigned long long& rPage = sub_00000001401EBB30(root) ? pPages->nSharedPage : pPages->nPage;
    unsigned long long nPage = rPage;
    unsigned long long nNew;
    if (bNext)
    {
        nNew = nPage + 1;
        if (nNew > nLast)
            nNew = bWrap ? 0 : nLast;
    }
    else if (!nPage) nNew = bWrap ? nLast : 0; else nNew = nPage - 1;
    if (nPage != nNew)
    {
        rPage = nNew;
        sub_00000001401EA160(root, sub_0000000140073B10(g_PlayerIndex));
    }
}
