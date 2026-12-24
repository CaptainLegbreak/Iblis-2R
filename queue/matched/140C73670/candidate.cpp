#include <cstring>
// Closes the panel named in the pending-panel string (if any), clears that string, then shows this panel.
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Panel_140C72830;
void sub_0000000140C72830(Panel_140C72830* pPanel, bool bForce);   // 0x0000000140C72830

struct PendingName_140C73670
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
extern PendingName_140C73670 g_0000000141C33C00;   // 0x0000000141C33C00

// 0x0000000140C73670
void sub_0000000140C73670(Panel_140C72830* pPanel)
{
    if (g_0000000141C33C00.nSize)
    {
        auto action = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
        auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        const char* szName = g_0000000141C33C00.pData;
        if (szName)
        {
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), szName, strlen(szName) + 1);
            m.flag = true;
        }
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
    ((String_1400357E0*)(&g_0000000141C33C00))->assign("", 0);
    sub_0000000140C72830(pPanel, true);
}
