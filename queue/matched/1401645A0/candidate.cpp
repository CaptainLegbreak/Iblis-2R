struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());

void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
struct Initializer_1401645A0
{
    Initializer_1401645A0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};

struct Device_00000001401643F0
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};
struct Channel_00000001401643F0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};
extern Device_00000001401643F0 g_0000000141E29D10[4];   // 0x0000000141E29D10
extern Channel_00000001401643F0 g_0000000141D1C820[8];   // 0x0000000141D1C820
extern _RTL_SRWLOCK g_0000000141E128B0;   // 0x0000000141E128B0

struct Bindings_1401645A0
{
    char aUnk00[0x1C8];
};
extern Bindings_1401645A0 g_0000000141F892A0[4];   // 0x0000000141F892A0
// iblis: differs the registry of input bindings, by its layout
void sub_00000001401634B0(Bindings_1401645A0* pBindings);   // 0x00000001401634B0
// iblis: differs the bindings of one device, by their size
void sub_0000000140162670(Bindings_1401645A0* pBindings);   // 0x0000000140162670

struct Lock_1401645A0
{
    Lock_1401645A0() { AcquireSRWLockExclusive(&g_0000000141E128B0); }
    ~Lock_1401645A0() { ReleaseSRWLockExclusive(&g_0000000141E128B0); }
};
inline Bindings_1401645A0* TheInput_1401645A0()
{
    static Initializer_1401645A0 s_tInit;
    return g_0000000141F892A0;
}
inline long long ChannelDevice_1401645A0(char nChannel)
{
    if (static_cast<unsigned char>(nChannel) <= 7)
        return g_0000000141D1C820[nChannel].nDeviceId;
    return -1;
}
inline int FindDevice_1401645A0(long long nDeviceId)
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (g_0000000141E29D10[i].nId == nDeviceId)
            return static_cast<int>(i);
    }
    return -1;
}

struct Event_1401645A0
{
    char aUnk00[0x10];
    char nChannel;                          // 0x10
};

// Reads the bindings again for the device that the event's channel belongs to; the event goes on to the others.
// 0x00000001401645A0
bool sub_00000001401645A0(Event_1401645A0* pEvent)
{
    TheInput_1401645A0();
    const int nDevice = FindDevice_1401645A0(ChannelDevice_1401645A0(pEvent->nChannel));
    Lock_1401645A0 tLock;
    sub_00000001401634B0(&g_0000000141F892A0[nDevice]);
    sub_0000000140162670(&g_0000000141F892A0[nDevice]);
    return false;
}
