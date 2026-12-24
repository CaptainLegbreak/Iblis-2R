
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
void sub_0000000140133C20(int x,int y); // 0x0000000140133C20
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char gap8[0xB0];bool bFlag;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern bool g_0000000141E076A5; // 0x0000000141E076A5
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
inline int CLIENT_GetInputMode() { return g_0000000141DEBBA8; }
void sub_00000001400915E0(); // 0x00000001400915E0
void sub_00000001405E3A20(int nX, int nY, bool bLeft); // 0x00000001405E3A20
extern bool g_0000000141DEBB2C; // 0x0000000141DEBB2C

// A mouse button event (0x38 bytes); only the position is read here.
struct MouseButtonEvent_1405E3C00
{
    int nButton;        // 0x00 (not read here)
    int nX;             // 0x04
    int nY;             // 0x08
    char gap0C[0x2C];
};

// The left mouse button went down: moves the cursor there, posts the event to InputMessage as LeftMouseButtonDown,
// remembers whether the UI took it and passes the press on.
// 0x00000001405E3C00
bool sub_00000001405E3C00(const MouseButtonEvent_1405E3C00* pEvent)
{
    const int nY = pEvent->nY;
    const int nX = pEvent->nX;
    g_0000000141DEBB2C = true;
    sub_0000000140133C20(nX, nY);
    auto action = sub_000000014005FAB0("eftMouseButtonDown", 0xaf64014c86022b6bull);
    auto target = sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull);
    Message m;
    m.data = nullptr;
    m.target = target;
    m.action = action;
    m.flag = false;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), pEvent, 0x38);
    if (g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*,Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*,void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
    if (g_0000000141E076A8)
    {
        g_0000000141E076A5 = g_0000000141E076A8->bFlag;
        if (g_0000000141E076A5 && CLIENT_GetInputMode() == 5)
            sub_00000001400915E0();
    }
    else
        g_0000000141E076A5 = false;
    sub_00000001405E3A20(pEvent->nX, pEvent->nY, true);
    return g_0000000141E076A5;
}
