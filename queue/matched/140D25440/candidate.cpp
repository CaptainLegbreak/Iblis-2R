// When the panel is set: updates the rarity entry (id, checked when the state is 1), then tells the loot filter item
// panel to refresh that rarity's checkbox, passing the id.
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Panel_140D25440;
void sub_0000000140D1E070(Panel_140D25440* pPanel, int nId, bool bChecked, bool bNotify);   // 0x0000000140D1E070

struct Entry_140D25440
{
    char pad00[8];
    Panel_140D25440* pPanel;        // 0x08
    int nId;                        // 0x10
    unsigned char nState;           // 0x14
};

// 0x0000000140D25440
void sub_0000000140D25440(Entry_140D25440* pEntry)
{
    if (!pEntry->pPanel)
        return;
    sub_0000000140D1E070(pEntry->pPanel, pEntry->nId, pEntry->nState == 1, true);
    auto action = sub_00000001400649B0("efreshRarityCheckbox", 0xaf640f4c86024335ull);
    auto target = sub_00000001400649B0("ootFilterItemPanelMessage", 0xaf64014c86022b6bull);
    Message m;
    m.data = nullptr;
    m.target = target;
    m.action = action;
    m.flag = false;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), &pEntry->nId, 4);
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
