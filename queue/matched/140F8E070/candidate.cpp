// non-original: the vtable pointer and the header counts are volatile to keep the order of their stores.
// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0EFB8;   // 0x0000000141E0EFB8
extern long long g_0000000141E0EF80;   // 0x0000000141E0EF80
extern const char g_00000001417B5CF0[];   // 0x00000001417B5CF0

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140F8D160(char* pObject);   // 0x0000000140F8D160

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F8E070
{
    Registered_140F8E070()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0EFB8;
            if (!nKey)
                nKey = ((long long)sub_0000000140F8D160((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0EF80, this);
        }
    }
};

// The base object, built by its own constructor.
struct Base_140F86600
{
    const void* volatile pVtbl;       // 0x00

    Base_140F86600();   // 0x0000000140F86600
};

struct Object_140F8E070 : Registered_140F8E070, Base_140F86600
{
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
    char aUnk50[0x8];
    void* p58;                        // 0x58
    void* p60;                        // 0x60
    void* p68;                        // 0x68
    void* p70;                        // 0x70
    void* p78;                        // 0x78
    void* p80;                        // 0x80
    void* p88;                        // 0x88
    void* p90;                        // 0x90
    void* p98;                        // 0x98
    void* pA0;                        // 0xA0
    void* pA8;                        // 0xA8
    void* pB0;                        // 0xB0
    void* pB8;                        // 0xB8
    void* pC0;                        // 0xC0
    void* pC8;                        // 0xC8
    void* pD0;                        // 0xD0
    void* pD8;                        // 0xD8
    void* pE0;                        // 0xE0
    void* pE8;                        // 0xE8
    void* pF0;                        // 0xF0
    void* pF8;                        // 0xF8
    void* p100;                       // 0x100
    void* p108;                       // 0x108
    void* p110;                       // 0x110
    void* p118;                       // 0x118
    void* p120;                       // 0x120
    void* p128;                       // 0x128
    void* p130;                       // 0x130
    void* p138;                       // 0x138
    void* p140;                       // 0x140
    void* p148;                       // 0x148
    long volatile n150;               // 0x150
    long volatile n154;               // 0x154
    void* p158;                       // 0x158
    void* p160;                       // 0x160
    long volatile n168;               // 0x168
    long volatile n16C;               // 0x16C
    void* p170;                       // 0x170
    void* p178;                       // 0x178

    Object_140F8E070();
};

// 0x0000000140F8E070
Object_140F8E070::Object_140F8E070()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    pVtbl = g_00000001417B5CF0;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    p58 = 0;
    p60 = 0;
    p68 = 0;
    p70 = 0;
    p78 = 0;
    p80 = 0;
    p88 = 0;
    p90 = 0;
    p98 = 0;
    pA0 = 0;
    pA8 = 0;
    pB0 = 0;
    pB8 = 0;
    pC0 = 0;
    pC8 = 0;
    pD0 = 0;
    pD8 = 0;
    pE0 = 0;
    pE8 = 0;
    pF0 = 0;
    pF8 = 0;
    p100 = 0;
    p108 = 0;
    p110 = 0;
    p118 = 0;
    p120 = 0;
    p128 = 0;
    p130 = 0;
    p138 = 0;
    p140 = 0;
    p148 = 0;
    n150 = 0;
    n154 = 0;
    p158 = 0;
    p160 = 0;
    n168 = 0;
    n16C = 0;
    p170 = 0;
    p178 = 0;
}
