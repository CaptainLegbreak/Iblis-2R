// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active,
// builds its base with the global setting, then clears its fields and its inline storage.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0F060;   // 0x0000000141E0F060
extern long long g_0000000141E0F058;   // 0x0000000141E0F058
extern int g_0000000142621D40;   // 0x0000000142621D40
extern const char g_00000001417B8A50[];   // 0x00000001417B8A50

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
long long sub_0000000140FAB830(void* pObject);   // 0x0000000140FAB830

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140FAE790
{
    Registered_140FAE790()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0F060;
            if (!nKey)
                nKey = sub_0000000140FAB830(this);
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0F058, this);
        }
    }
};

struct Base_140FA2E70;
void sub_0000000140FA2E70(Base_140FA2E70* pThis, int nSetting);   // 0x0000000140FA2E70

struct Object_140FAE790 : Registered_140FAE790
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x150 - 0x008];
    long long n150;                         // 0x150
    char unk0x158[0x9B0 - 0x158];
    long long n9B0;                         // 0x9B0
    int n9B8;                               // 0x9B8
    char unk0x9BC[0x9C0 - 0x9BC];
    long long n9C0;                         // 0x9C0
    long long n9C8;                         // 0x9C8

    Object_140FAE790();
};

// 0x0000000140FAE790
Object_140FAE790::Object_140FAE790()
{
    sub_0000000140FA2E70((Base_140FA2E70*)this, g_0000000142621D40);
    pVtbl = g_00000001417B8A50;
    n150 = 0;
    n9B0 = 0;
    n9B8 = 0;
    n9C0 = 0;
    n9C8 = 0;
    memset((void*)(((unsigned long long)this + 0x19B) & ~7ull), 0, 0x810);
}
