// 0x000000014007EC90  asks the panel manager to open the EULA modal, then tells the stored callback the owner's id
// and its two flags
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Info_14007EC90
{
    int nId;                        // 0x00
    bool b4;                        // 0x04
    bool b5;                        // 0x05
    bool b6;                        // 0x06
    void* p8;                       // 0x08
};

struct Callback_14007EC90
{
    virtual void Slot0();
    virtual void Invoke(Info_14007EC90* pInfo);
};

struct Source_14007EC90
{
    char pad0[8];
    int nId;                        // 0x08
};

struct Owner_14007EC90
{
    char pad0[8];
    Source_14007EC90* pSource;      // 0x08
    bool b10;                       // 0x10
    bool b11;                       // 0x11
    char pad12[6];
    unsigned long long nCallback;   // 0x18  the callback itself, or a pointer to it with the low bit set
};

__forceinline Callback_14007EC90* GetCallback(Owner_14007EC90* pOwner)
{
    Callback_14007EC90* pCallback = reinterpret_cast<Callback_14007EC90*>(&pOwner->nCallback);
    if (*reinterpret_cast<unsigned char*>(&pOwner->nCallback) & 1)
        pCallback = reinterpret_cast<Callback_14007EC90*>(pOwner->nCallback & ~1ull);
    return pCallback;
}

// 0x000000014007EC90
void sub_000000014007EC90(Owner_14007EC90* pOwner)
{
    auto action = sub_000000014005FAB0("penPanel", 0xaf64024c86022d1eull);
    auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.target = target;
    m.action = action;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "EULAModal", 0xA);
    m.flag = true;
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
    Info_14007EC90 tInfo;
    tInfo.nId = pOwner->pSource->nId;
    tInfo.b4 = pOwner->b10;
    tInfo.b6 = pOwner->b11;
    tInfo.b5 = false;
    tInfo.p8 = nullptr;
    GetCallback(pOwner)->Invoke(&tInfo);
}
