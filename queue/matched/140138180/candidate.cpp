struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
struct Initializer_140138180
{
    Initializer_140138180()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

struct Device_0000000140137FD0
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};
struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};
extern Device_0000000140137FD0 g_0000000141D3AA90[4];   // 0x0000000141D3AA90
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670
extern _RTL_SRWLOCK g_0000000141D23630;   // 0x0000000141D23630

struct Bindings_140138180
{
    char aUnk00[0x1C8];
};
extern Bindings_140138180 g_0000000141E99E90[4];   // 0x0000000141E99E90
void sub_0000000140137220(Bindings_140138180* pBindings);   // 0x0000000140137220
// iblis: differs the bindings of one device, by their size
void sub_00000001401363E0(Bindings_140138180* pBindings);   // 0x00000001401363E0

struct Lock_140138180
{
    Lock_140138180() { AcquireSRWLockExclusive(&g_0000000141D23630); }
    ~Lock_140138180() { ReleaseSRWLockExclusive(&g_0000000141D23630); }
};
inline Bindings_140138180* TheInput_140138180()
{
    static Initializer_140138180 s_tInit;
    return g_0000000141E99E90;
}
inline long long ChannelDevice_140138180(char nChannel)
{
    if (static_cast<unsigned char>(nChannel) <= 7)
        return g_0000000141C2D670[nChannel].nDeviceId;
    return -1;
}
inline int FindDevice_140138180(long long nDeviceId)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (g_0000000141D3AA90[i].nId == nDeviceId)
            return static_cast<int>(i);
    }
    return -1;
}

struct Event_140138180
{
    char aUnk00[0x10];
    char nChannel;                          // 0x10
};

// Reads the bindings again for the device that the event's channel belongs to; the event goes on to the others.
// 0x0000000140138180
bool sub_0000000140138180(Event_140138180* pEvent)
{
    TheInput_140138180();
    const int nDevice = FindDevice_140138180(ChannelDevice_140138180(pEvent->nChannel));
    Lock_140138180 tLock;
    sub_0000000140137220(&g_0000000141E99E90[nDevice]);
    sub_00000001401363E0(&g_0000000141E99E90[nDevice]);
    return false;
}
