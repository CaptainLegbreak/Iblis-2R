typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0EDE8;   // 0x0000000141E0EDE8
extern long long g_0000000141E0EE00;   // 0x0000000141E0EE00
extern const char g_00000001417B17B8[];   // 0x00000001417B17B8

void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60

struct Header_140F6F4F0
{
    int nValue08;                     // 0x08
    int nValue0C;                     // 0x0C
    int nValue10;                     // 0x10
    short nValue14;                   // 0x14
    int nValue18;                     // 0x18

    Header_140F6F4F0()
    {
        nValue08 = 0;
        nValue0C = 0;
        nValue18 = 0;
        nValue10 = 0;
        nValue14 = 0;
    }
};

struct Vtbl_140F6F4F0
{
    const void* pVtbl;                // 0x00
};

struct Object_140F6F4F0 : Vtbl_140F6F4F0, Header_140F6F4F0
{
    char _unk0x1C[0x1C];
    void* pValue38;                   // 0x38
    void* pValue40;                   // 0x40
    void* pValue48;                   // 0x48
    void* pValue50;                   // 0x50
    int nValue58;                     // 0x58

    Object_140F6F4F0();
};

long long sub_0000000140F6F260(Object_140F6F4F0* pObject);   // 0x0000000140F6F260

// Registers the new object with the current context while one is active, then clears its fields.
// 0x0000000140F6F4F0
Object_140F6F4F0::Object_140F6F4F0()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    if (bActive)
    {
        long long nKey = g_0000000141E0EE00;
        if (!nKey)
            nKey = sub_0000000140F6F260(this);
        sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0EDE8, this);
    }
    pVtbl = g_00000001417B17B8;
    pValue38 = nullptr;
    pValue40 = nullptr;
    pValue48 = nullptr;
    pValue50 = nullptr;
    nValue58 = 0;
}
