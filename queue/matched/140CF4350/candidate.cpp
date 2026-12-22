#include <cstring>
// Closes the panel named in the pending-panel string (if any), clears that string, then shows this panel.
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char pad[0xD0];bool bClosing;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct Panel_140CF3200;
void sub_0000000140CF3200(Panel_140CF3200* pPanel, bool bForce);   // 0x0000000140CF3200

struct PendingName_140CF4350
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
extern PendingName_140CF4350 g_0000000141D22E20;   // 0x0000000141D22E20
// iblis: differs it is a string object (text pointer, then its length at +8), read here through both fields

// 0x0000000140CF4350
void sub_0000000140CF4350(Panel_140CF3200* pPanel)
{
    if (g_0000000141D22E20.nSize)
    {
        auto action = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
        auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
        Message m;
        m.data = nullptr;
        m.flag = true;
        m.target = target;
        m.action = action;
        const char* szName = g_0000000141D22E20.pData;
        if (szName)
        {
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), szName, strlen(szName) + 1);
            m.flag = true;
        }
        if (g_0000000141EF6910)
        {
            using Dispatch = void(*)(UI*, Message*);
            reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
        }
        if (m.data)
        {
            using Free = void(*)(void*, void*);
            auto a = reinterpret_cast<void***>(g_0000000141A87F18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    sub_0000000140069E00(&g_0000000141D22E20, g_00000001415F6C40, 0);
    sub_0000000140CF3200(pPanel, true);
}
