struct Unit;
struct Unit_140236970;
struct Storage;

struct Widget
{
    char _unk0x000[0x168];
    Widget* selected;                                // +0x168
    Widget* pSelected0x170;                          // +0x170
};

bool sub_00000001401A79E0(Widget* root);             // 0x00000001401A79E0
bool sub_00000001401A9560(Widget* root);             // 0x00000001401A9560
void sub_00000001401A7C50(Widget* root, Unit* pPlayer);   // 0x00000001401A7C50
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(int);   // 0x000000014006B290
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
long long sub_000000014023ECA0(Storage* storage);   // 0x000000014023ECA0
int sub_000000014023E720();   // 0x000000014023E720

// The bank panel's page numbers, kept in the widget's two selection slots.
struct BankPages_1401A9470
{
    char _unk0x000[0x168];
    unsigned long long nPage;                        // +0x168
    unsigned long long nSharedPage;                  // +0x170
};

// Moves the bank panel to the next or previous page, wrapping around when asked, and refreshes it on a change.
// 0x00000001401A9470
// non-original: __restrict, gives the original's order of loads and stores
void sub_00000001401A9470(Widget* __restrict root, bool bNext, bool bWrap)
{
    if (sub_00000001401A79E0(root) != true)
        return;
    unsigned long long nCount;
    if (sub_00000001401A9560(root))
        nCount = sub_000000014023ECA0((Storage*)sub_0000000140236970((Unit_140236970*)sub_000000014006B290(g_PlayerIndex)));
    else
    {
        sub_000000014006B290(g_PlayerIndex);
        nCount = (unsigned int)sub_000000014023E720();
    }
    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nLast { unsigned long long value; };
    Holder_nLast t_nLast;
    t_nLast.value = nCount - 1; unsigned long long& nLast = t_nLast.value;
    BankPages_1401A9470* pPages = (BankPages_1401A9470*)root;
    unsigned long long& rPage = sub_00000001401A9560(root) ? pPages->nSharedPage : pPages->nPage;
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
        sub_00000001401A7C50(root, sub_000000014006B290(g_PlayerIndex));
    }
}
