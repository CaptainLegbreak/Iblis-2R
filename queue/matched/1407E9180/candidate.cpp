// non-original: the vtable pointer and the header counts are volatile to keep the order of their stores.
// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141DE8058;   // 0x0000000141DE8058
extern long long g_0000000141DE8050;   // 0x0000000141DE8050
extern const char g_0000000141755E60[];   // 0x0000000141755E60

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
long long sub_00000001407E8C50(void* pObject);   // 0x00000001407E8C50

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_1407E9180
{
    Registered_1407E9180()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141DE8058;
            if (!nKey)
                nKey = sub_00000001407E8C50(this);
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141DE8050, this);
        }
    }
};

struct Object_1407E9180 : Registered_1407E9180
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
    char aUnk58[0x8];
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

    Object_1407E9180();
};

// 0x00000001407E9180
Object_1407E9180::Object_1407E9180()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    pVtbl = g_0000000141755E60;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    p50 = 0;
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
}
