// The constructor of an object the allocation tracker knows about: it registers itself while a tracker is active,
// builds its base with the global setting, then clears its fields and its inline storage.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FE28;   // 0x0000000141D1FE28
extern long long g_0000000141D1FE30;   // 0x0000000141D1FE30
extern int g_00000001425321E0;   // 0x00000001425321E0
extern const char g_00000001416CB478[];   // 0x00000001416CB478

void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
long long sub_0000000140F27500(void* pObject);   // 0x0000000140F27500

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object under its class's key, made on first use. The tracker's first argument is one it never reads.
struct Registered_140F2A460
{
    Registered_140F2A460()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FE28;
            if (!nKey)
                nKey = sub_0000000140F27500(this);
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FE30, this);
        }
    }
};

void* Base_140F1EB40(void* pObject, int nValue);   // 0x0000000140F1EB40

struct Object_140F2A460 : Registered_140F2A460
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

    Object_140F2A460();
};

// 0x0000000140F2A460
Object_140F2A460::Object_140F2A460()
{
    Base_140F1EB40(this, g_00000001425321E0);
    pVtbl = g_00000001416CB478;
    memset(&n150, 0, sizeof(n150));
    n9B0 = 0;
    n9B8 = 0;
    n9C0 = 0;
    n9C8 = 0;
    memset((void*)(((unsigned long long)this + 0x19B) & ~7ull), 0, 0x810);
}
