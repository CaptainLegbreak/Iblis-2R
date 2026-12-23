extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0ED50;   // 0x0000000141E0ED50
extern long long g_0000000141E0ED70;   // 0x0000000141E0ED70
extern void* g_00000001417B08B8[];   // 0x00000001417B08B8
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140F5B0B0(char* pObject);   // 0x0000000140F5B0B0

struct Owner_F5B7C0;
struct Guard_140F5B440 { long volatile* pLock; };
struct Call_140F5B440
{
    Owner_F5B7C0* pCallback;
    void (* volatile pfnInvoke)(Owner_F5B7C0* pOwner);
};
struct SharedLock_14093E9A0;
extern SharedLock_14093E9A0 g_0000000141EBB628;   // 0x0000000141EBB628
struct Event_140FA8870;
extern Event_140FA8870 g_0000000141EBB618;   // 0x0000000141EBB618
void sub_000000014093E9A0(Guard_140F5B440* pGuard, void* pMutex);   // 0x000000014093E9A0
// iblis: differs the guard is only constructed here (its returned pointer is unused) on the lock at g_141EBB628, which this unit reads as raw storage
struct Array_140F0F2C0;
struct Index_140F0F2C0 { unsigned char n; };
struct Delegate_140F0F2C0;
Index_140F0F2C0* sub_0000000140F0F2C0(Array_140F0F2C0* pArray, Index_140F0F2C0* pIndex, const Delegate_140F0F2C0* pDelegate);   // 0x0000000140F0F2C0
void* sub_00000001403264A0(void* pObject);   // 0x00000001403264A0
struct Owner_F5B7C0;
void sub_0000000140F5B840(Owner_F5B7C0* pOwner);   // 0x0000000140F5B840

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

struct Registered_140F5B440
{
    Registered_140F5B440()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0ED50;
            if (!nKey)
                nKey = ((long long)sub_0000000140F5B0B0((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0ED70, this);
        }
    }
};

struct Object_140F5B440 : Registered_140F5B440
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

    Object_140F5B440();
};

// 0x0000000140F5B440
Object_140F5B440::Object_140F5B440()
{
    Call_140F5B440 tCall;
    n08 = 0;
    n0C = 0;
    n18 = 0;
    n10 = 0;
    n14 = 0;
    *(const void* volatile*)&pVtbl = g_00000001417B08B8;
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
    tCall.pfnInvoke = sub_0000000140F5B840;
    nCC = 0;
    tCall.pCallback = (Owner_F5B7C0*)sub_00000001403264A0(this);
    Guard_140F5B440 tGuard;
    sub_000000014093E9A0(&tGuard, &g_0000000141EBB628);
    Index_140F0F2C0 tIndex;
    sub_0000000140F0F2C0((Array_140F0F2C0*)&g_0000000141EBB618, &tIndex, (const Delegate_140F0F2C0*)&tCall);
    _mm_mfence();
    _InterlockedExchange(tGuard.pLock, 0);
}
