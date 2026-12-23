struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* pSection, unsigned long nSpinCount);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0F0A0;   // 0x0000000141E0F0A0
extern long long g_0000000141E0F0B0;   // 0x0000000141E0F0B0
extern int g_0000000142621D48;   // 0x0000000142621D48
extern void* const g_00000001417B9130[];   // 0x00000001417B9130

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140FBBD50(char* pObject);   // 0x0000000140FBBD50

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

struct Registered_140FBC300
{
    Registered_140FBC300()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0F0A0;
            if (!nKey)
                nKey = ((long long)sub_0000000140FBBD50((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0F0B0, this);
        }
    }
};

struct Base_140FA2E70
{
    void* const* pVtbl;                     // 0x000
    char aUnknown008[0x148 - 0x008];

    Base_140FA2E70(int nValue);   // 0x0000000140FA2E70
};

struct Pair_140FBC300
{
    int nFirst;
    int nSecond;
};

struct Object_140FBC300 : Registered_140FBC300, Base_140FA2E70
{
    void* volatile p148;                    // 0x148
    void* p150;                             // 0x150
    void* p158;                             // 0x158
    void* p160;                             // 0x160
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    CRITICAL_SECTION tLock;                 // 0x180
    short n1A8;                             // 0x1A8
    int n1AC;                               // 0x1AC
    int n1B0;                               // 0x1B0
    char aUnknown1B4[4];
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    long volatile n1C8;                     // 0x1C8
    int n1CC;                               // 0x1CC

    Object_140FBC300();
};

// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active, runs
// the base set-up, then clears its fields and makes its lock.
// non-original: p148 and n1C8 are volatile to keep the order of the stores around them.
// 0x0000000140FBC300
Object_140FBC300::Object_140FBC300()
    : Base_140FA2E70(g_0000000142621D48)
{
    pVtbl = g_00000001417B9130;
    p148 = nullptr;
    p150 = nullptr;
    p158 = nullptr;
    p160 = nullptr;
    p168 = nullptr;
    p170 = nullptr;
    p178 = nullptr;
    InitializeCriticalSectionAndSpinCount(&tLock, 0x20);
    n1A8 = 0;
    n1AC = 0;
    n1B0 = 0;
    p1B8 = nullptr;
    p1C0 = nullptr;
    n1C8 = 0;
    n1CC = 0;
}
