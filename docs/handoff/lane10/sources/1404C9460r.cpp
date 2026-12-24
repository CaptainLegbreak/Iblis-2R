struct Selection_1404C9C90
{
    unsigned long long nIndex;                         // +0x00
    bool bValid;                                       // +0x08
};

struct ItemRef_1404C9C90
{
    int nMode;                                         // +0x00
    unsigned long long nIndex;                         // +0x08
@C};

extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern Selection_1404C9C90 g_0000000141E157C8;   // 0x0000000141E157C8
extern Selection_1404C9C90 g_0000000141E157F0;   // 0x0000000141E157F0
extern void** g_0000000141E157D8;   // 0x0000000141E157D8
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs the list's count is compared here as a 64-bit size
extern void** g_0000000141E15818;   // 0x0000000141E15818
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs the list's count is compared here as a 64-bit size

struct Item_140D37580;
struct Owner_140D37580;

inline bool IsValid_1404C9460(@P)
{
    return (!tRef.nMode ? g_0000000141E157E0 : g_0000000141E15820) > tRef.nIndex;
}

inline Item_140D37580* GetEntry_1404C9460(@P)
{
    return static_cast<Item_140D37580*>((!tRef.nMode ? g_0000000141E157D8 : g_0000000141E15818)[tRef.nIndex]);
}

@F
// The selected character of the current mode's list, or null when none is selected.
// 0x00000001404C9460
Item_140D37580* sub_00000001404C9460(Owner_140D37580*)
{
    const bool bOnline = g_0000000141D706B0 == 1;
    const Selection_1404C9C90& tSelection = @S;
    Item_140D37580* pResult = nullptr;
    if (tSelection.bValid)
    {
@B    }
    return pResult;
}
