// non-original: the vtable pointer and the header counts are volatile to keep the order of their stores.
// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, then
// clears its fields.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0ED58;   // 0x0000000141E0ED58
extern long long g_0000000141E0ED60;   // 0x0000000141E0ED60
extern const char g_00000001417B08E8[];   // 0x00000001417B08E8

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140F59850(char* pObject);   // 0x0000000140F59850

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F5AD70
{
    Registered_140F5AD70()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0ED58;
            if (!nKey)
                nKey = ((long long)sub_0000000140F59850((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0ED60, this);
        }
    }
};

struct Object_140F5AD70 : Registered_140F5AD70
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
    int n60;                          // 0x60
    char aUnk64[0x4C];
    int nB0;                          // 0xB0
    char aUnkB4[0x54];
    void* p108;                       // 0x108
    char aUnk110[0x4];
    int n114;                         // 0x114

    Object_140F5AD70();
};

// 0x0000000140F5AD70
Object_140F5AD70::Object_140F5AD70()
{
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    pVtbl = g_00000001417B08E8;
    p38 = 0;
    p40 = 0;
    p48 = 0;
    p50 = 0;
    n60 = 0;
    nB0 = 0;
    p108 = 0;
    n114 = 0;
}
