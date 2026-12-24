extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FB18;   // 0x0000000141D1FB18
extern long long g_0000000141D1FB40;   // 0x0000000141D1FB40
extern void* g_00000001416C32C0[];   // 0x00000001416C32C0
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
struct ClassInfo;
ClassInfo* sub_0000000140ED6D80(char* pObject);   // 0x0000000140ED6D80

struct Owner_F5B7C0;
struct Guard_140ED7110 { long volatile* pLock; };
struct Call_140ED7110
{
    Owner_F5B7C0* pCallback;
    void (* volatile pfnInvoke)(Owner_F5B7C0* pOwner);
};
struct SharedLock_1408CD130;
extern SharedLock_1408CD130 g_0000000141DCC188;   // 0x0000000141DCC188
struct Event_140F24540;
extern Event_140F24540 g_0000000141DCC178;   // 0x0000000141DCC178
void sub_00000001408CD130(Guard_140ED7110* pGuard, void* pMutex);   // 0x00000001408CD130
// iblis: differs the guard is only constructed here (its returned pointer is unused) on the lock at g_141DCC188, which this unit reads as raw storage
struct Array_140E8AF90;
struct Index_140E8AF90 { unsigned char n; };
struct Delegate_140E8AF90;
Index_140E8AF90* sub_0000000140E8AF90(Array_140E8AF90* pArray, Index_140E8AF90* pIndex, const Delegate_140E8AF90* pDelegate);   // 0x0000000140E8AF90
void* sub_00000001402DCFB0(void* pObject);   // 0x00000001402DCFB0
struct Owner_F5B7C0;
void sub_0000000140ED7510(Owner_F5B7C0* pOwner);   // 0x0000000140ED7510

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

struct Registered_140ED7110
{
    Registered_140ED7110()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FB18;
            if (!nKey)
                nKey = ((long long)sub_0000000140ED6D80((char*)this));
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FB40, this);
        }
    }
};

struct Object_140ED7110 : Registered_140ED7110
{
    const void* pVtbl;                      // 0x00
    int n08;                                // 0x08
    volatile int n0C;                       // 0x0C, inferred: written on its own beside another zeroed int
    int n10;                                // 0x10
    short n14;                              // 0x14
    int n18;                                // 0x18
    char unk0x1C[0x38 - 0x1C];
    void* a38[18];                          // 0x38
    int nC8;                                // 0xC8
    volatile int nCC;                       // 0xCC, inferred: written on its own beside another zeroed int

    Object_140ED7110();
};

// 0x0000000140ED7110
Object_140ED7110::Object_140ED7110()
{
    Call_140ED7110 tCall;
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    *(const void* volatile*)&pVtbl = g_00000001416C32C0;
    a38[0] = nullptr;
    a38[1] = nullptr;
    a38[2] = nullptr;
    a38[3] = nullptr;
    a38[4] = nullptr;
    a38[5] = nullptr;
    a38[6] = nullptr;
    a38[7] = nullptr;
    a38[8] = nullptr;
    a38[9] = nullptr;
    a38[10] = nullptr;
    a38[11] = nullptr;
    a38[12] = nullptr;
    a38[13] = nullptr;
    a38[14] = nullptr;
    a38[15] = nullptr;
    a38[16] = nullptr;
    a38[17] = nullptr;
    nC8 = 0;
    tCall.pfnInvoke = sub_0000000140ED7510;
    nCC = 0;
    tCall.pCallback = (Owner_F5B7C0*)sub_00000001402DCFB0(this);
    Guard_140ED7110 tGuard;
    sub_00000001408CD130(&tGuard, &g_0000000141DCC188);
    Index_140E8AF90 tIndex;
    sub_0000000140E8AF90((Array_140E8AF90*)&g_0000000141DCC178, &tIndex, (const Delegate_140E8AF90*)&tCall);
    _mm_mfence();
    _InterlockedExchange(tGuard.pLock, 0);
}
