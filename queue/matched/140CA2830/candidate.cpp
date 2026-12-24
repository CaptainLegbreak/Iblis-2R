// When the panel is set: updates the rarity entry (id, checked when the state is 1), then tells the loot filter item
// panel to refresh that rarity's checkbox, passing the id.
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Panel_140CA2830;
void sub_0000000140C9B460(Panel_140CA2830* pPanel, int nId, bool bChecked, bool bNotify);   // 0x0000000140C9B460

struct Entry_140CA2830
{
    char pad00[8];
    Panel_140CA2830* pPanel;        // 0x08
    int nId;                        // 0x10
    unsigned char nState;           // 0x14
};

// 0x0000000140CA2830
void sub_0000000140CA2830(Entry_140CA2830* pEntry)
{
    if (!pEntry->pPanel)
        return;
    sub_0000000140C9B460(pEntry->pPanel, pEntry->nId, pEntry->nState == 1, true);
    auto action = sub_000000014005FAB0("efreshRarityCheckbox", 0xaf640f4c86024335ull);
    auto target = sub_000000014005FAB0("ootFilterItemPanelMessage", 0xaf64014c86022b6bull);
    Message m;
    m.data = nullptr;
    m.target = target;
    m.action = action;
    m.flag = false;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), &pEntry->nId, 4);
    if (g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
}
