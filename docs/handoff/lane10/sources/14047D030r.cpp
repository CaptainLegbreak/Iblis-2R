struct Selection_14047D860
{
    unsigned long long nIndex;                         // +0x00
    bool bValid;                                       // +0x08
};

struct ItemRef_14047D860
{
    int nMode;                                         // +0x00
    unsigned long long nIndex;                         // +0x08
@C};

extern int g_0000000141C814A4;   // 0x0000000141C814A4
extern Selection_14047D860 g_0000000141D26548;   // 0x0000000141D26548
extern Selection_14047D860 g_0000000141D26570;   // 0x0000000141D26570
extern void** g_0000000141D26558;   // 0x0000000141D26558
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141D26560;   // 0x0000000141D26560
// iblis: differs the list's count is compared here as a 64-bit size
extern void** g_0000000141D26598;   // 0x0000000141D26598
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141D265A0;   // 0x0000000141D265A0
// iblis: differs the list's count is compared here as a 64-bit size

struct Item_140CB4170;
struct Owner_140CB4170;

inline bool IsValid_14047D030(@P)
{
    return (!tRef.nMode ? g_0000000141D26560 : g_0000000141D265A0) > tRef.nIndex;
}

inline Item_140CB4170* GetEntry_14047D030(@P)
{
    return static_cast<Item_140CB4170*>((!tRef.nMode ? g_0000000141D26558 : g_0000000141D26598)[tRef.nIndex]);
}

@F
// The selected character of the current mode's list, or null when none is selected.
// 0x000000014047D030
Item_140CB4170* sub_000000014047D030(Owner_140CB4170*)
{
    const bool bOnline = g_0000000141C814A4 == 1;
    const Selection_14047D860& tSelection = @S;
    Item_140CB4170* pResult = nullptr;
    if (tSelection.bValid)
    {
@B    }
    return pResult;
}
