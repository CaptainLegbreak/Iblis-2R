// Sets the pending flag, moves the cursor to the event's position, sends a "indableMouseButtonDown" input message carrying the
// 0x38-byte event to the UI and returns the UI's +0xB8 flag (false when there is no UI).
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
void sub_000000014015F160(int x,int y); // 0x000000014015F160
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;char gap8[0xB0];bool bFlag;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern bool g_0000000141EDADCC; // 0x0000000141EDADCC

// A mouse button event (0x38 bytes); only the position is read here.
struct MouseButtonEvent_140653930
{
    int nButton;        // 0x00 (not read here)
    int nX;             // 0x04
    int nY;             // 0x08
    char gap0C[0x2C];
};

// 0x0000000140653930
bool sub_0000000140653930(const MouseButtonEvent_140653930* pEvent)
{
    const int nY = pEvent->nY;
    const int nX = pEvent->nX;
    g_0000000141EDADCC = true;
    sub_000000014015F160(nX, nY);
    auto action = sub_00000001400649B0("indableMouseButtonDown", 0xaf63ff4c86022805ull);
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
    return g_0000000141EF6910 ? g_0000000141EF6910->bFlag : false;
}
