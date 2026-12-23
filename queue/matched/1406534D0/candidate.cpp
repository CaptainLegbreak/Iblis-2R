
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
void sub_000000014015F160(int x,int y); // 0x000000014015F160
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char gap8[0xB0];bool bFlag;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern bool g_0000000141EF690D; // 0x0000000141EF690D
int sub_000000014015FE80(); // 0x000000014015FE80
void sub_00000001400A1E60(); // 0x00000001400A1E60
void sub_00000001406532F0(int nX, int nY, bool bLeft); // 0x00000001406532F0
extern bool g_0000000141EDADCC; // 0x0000000141EDADCC

// A mouse button event (0x38 bytes); only the position is read here.
struct MouseButtonEvent_1406534D0
{
    int nButton;        // 0x00 (not read here)
    int nX;             // 0x04
    int nY;             // 0x08
    char gap0C[0x2C];
};

// The left mouse button went down: moves the cursor there, posts the event to InputMessage as LeftMouseButtonDown,
// remembers whether the UI took it and passes the press on.
// 0x00000001406534D0
bool sub_00000001406534D0(const MouseButtonEvent_1406534D0* pEvent)
{
    const int nY = pEvent->nY;
    const int nX = pEvent->nX;
    g_0000000141EDADCC = true;
    sub_000000014015F160(nX, nY);
    auto action = sub_00000001400649B0("eftMouseButtonDown", 0xaf64014c86022b6bull);
    auto target = sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull);
    Message m;
    m.data = nullptr;
    m.target = target;
    m.action = action;
    m.flag = false;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), pEvent, 0x38);
    if (g_0000000141EF6910)
    {
        using Dispatch = void(*)(UI*,Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, &m);
    }
    if (m.data)
    {
        using Free = void(*)(void*,void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, m.data);
    }
    if (g_0000000141EF6910)
    {
        g_0000000141EF690D = g_0000000141EF6910->bFlag;
        if (g_0000000141EF690D && sub_000000014015FE80() == 5)
            sub_00000001400A1E60();
    }
    else
        g_0000000141EF690D = false;
    sub_00000001406532F0(pEvent->nX, pEvent->nY, true);
    return g_0000000141EF690D;
}
