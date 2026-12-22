// non-original: the vtable pointer and the header counts are volatile to keep the order of their stores.
// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0E8F8;   // 0x0000000141E0E8F8
extern long long g_0000000141E0E900;   // 0x0000000141E0E900
extern const char g_00000001417AFBF8[];   // 0x00000001417AFBF8

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
long long sub_0000000140F00BB0(void* pObject);   // 0x0000000140F00BB0

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F02930
{
    Registered_140F02930()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0E8F8;
            if (!nKey)
                nKey = sub_0000000140F00BB0(this);
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0E900, this);
        }
    }
};

struct Object_140F02930 : Registered_140F02930
{
    const void* volatile pVtbl;       // 0x00
    long volatile n08;                // 0x08
    long volatile n0C;                // 0x0C
    int n10;                          // 0x10
    short n14;                        // 0x14
    char aUnk16[0x2];
    long volatile n18;                // 0x18
    char aUnk1C[0x1C];
    void* p38;                        // 0x38
    void* p40;                        // 0x40
    void* p48;                        // 0x48
    void* p50;                        // 0x50
    void* p58;                        // 0x58
    void* p60;                        // 0x60
    void* p68;                        // 0x68
    void* p70;                        // 0x70
    void* p78;                        // 0x78
    char aUnk80[0x38];
    void* pB8;                        // 0xB8
    void* pC0;                        // 0xC0
    long volatile nC8;                // 0xC8
    long volatile nCC;                // 0xCC
    void* pD0;                        // 0xD0
    void* pD8;                        // 0xD8
    long volatile nE0;                // 0xE0
    long volatile nE4;                // 0xE4
    void* pE8;                        // 0xE8
    void* pF0;                        // 0xF0
    long volatile nF8;                // 0xF8
    long volatile nFC;                // 0xFC
    void* p100;                       // 0x100
    void* p108;                       // 0x108
    long volatile n110;               // 0x110
    long volatile n114;               // 0x114
    void* p118;                       // 0x118
    void* p120;                       // 0x120
    long volatile n128;               // 0x128
    long volatile n12C;               // 0x12C
    void* p130;                       // 0x130
    void* p138;                       // 0x138
    long volatile n140;               // 0x140
    long volatile n144;               // 0x144
    void* p148;                       // 0x148
    void* p150;                       // 0x150
    void* p158;                       // 0x158
    void* p160;                       // 0x160
    int n168;                         // 0x168

    Object_140F02930();
};

// 0x0000000140F02930
Object_140F02930::Object_140F02930()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    pVtbl = g_00000001417AFBF8;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    n10 = 0;
    n14 = 0;
    p50 = 0;
    p58 = 0;
    p60 = 0;
    p68 = 0;
    p70 = 0;
    p78 = 0;
    pB8 = 0;
    pC0 = 0;
    nC8 = 0;
    nCC = 0;
    pD0 = 0;
    pD8 = 0;
    nE0 = 0;
    nE4 = 0;
    pE8 = 0;
    pF0 = 0;
    nF8 = 0;
    nFC = 0;
    p100 = 0;
    p108 = 0;
    n110 = 0;
    n114 = 0;
    p118 = 0;
    p120 = 0;
    n128 = 0;
    n12C = 0;
    p130 = 0;
    p138 = 0;
    n140 = 0;
    n144 = 0;
    p148 = 0;
    p150 = 0;
    p158 = 0;
    p160 = 0;
    n168 = 4294967295;
}
