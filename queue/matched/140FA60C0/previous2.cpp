struct Unk140950E60Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk140950E60Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141D38130;   // 0x0000000141D38130

struct Matrix_14104E650
{
    Unk140950E60Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_14104E650 AlignedMatrix_14104E650;
extern AlignedMatrix_14104E650 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs here the four 16-byte rows are read as one identity matrix, not as the store's header

extern const char g_00000001417B37C8[];   // 0x00000001417B37C8

struct Transform_14104E650
{
    const void* pVtbl;                  // 0x00
    Unk140950E60Quat tRotation;         // 0x08
    Matrix_14104E650 tMatrix;           // 0x18
    void* pFirst;                       // 0x58
    void* pSecond;                      // 0x60
    void* pThird;                       // 0x68
};

// Sets the vtable, the identity rotation and matrix, and clears the three pointers.
// 0x000000014104E650
static __declspec(noinline) Transform_14104E650* sub_000000014104E650(Transform_14104E650* pThis)
{
    pThis->pVtbl = g_00000001417B37C8;
    pThis->tRotation = g_0000000141D38130;
    pThis->tMatrix.aRows[0] = g_0000000142091C90.aRows[0];
    pThis->tMatrix.aRows[1] = g_0000000142091C90.aRows[1];
    pThis->tMatrix.aRows[2] = g_0000000142091C90.aRows[2];
    pThis->tMatrix.aRows[3] = g_0000000142091C90.aRows[3];
    pThis->pFirst = nullptr;
    pThis->pSecond = nullptr;
    pThis->pThird = nullptr;
    return pThis;
}

extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0F048;   // 0x0000000141E0F048
extern long long g_0000000141E0F040;   // 0x0000000141E0F040
extern void* g_00000001417B7978[];   // 0x00000001417B7978
extern void* g_00000001417B7A10[];   // 0x00000001417B7A10
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
long long sub_0000000140FA34E0(void* pObject);   // 0x0000000140FA34E0

struct Owner_140FA7000_140FA6480;
struct Guard_140FA60C0 { long volatile* pLock; };
struct Call_140FA60C0
{
    Owner_140FA7000_140FA6480* pCallback;
    void (* volatile pfnInvoke)(Owner_140FA7000_140FA6480* pOwner);
};
struct SharedLock_14093E9A0;
extern SharedLock_14093E9A0 g_0000000141EBB628;   // 0x0000000141EBB628
extern char g_0000000141EBB618;   // 0x0000000141EBB618
void sub_000000014093E9A0(Guard_140FA60C0* pGuard, void* pMutex);   // 0x000000014093E9A0
// iblis: differs the guard is only constructed here (its returned pointer is unused) on the lock at g_141EBB628, which this unit reads as raw storage
struct Array_140F0F2C0;
struct Index_140F0F2C0 { unsigned char n; };
struct Delegate_140F0F2C0;
Index_140F0F2C0* sub_0000000140F0F2C0(Array_140F0F2C0* pArray, Index_140F0F2C0* pIndex, const Delegate_140F0F2C0* pDelegate);   // 0x0000000140F0F2C0
void* sub_00000001403264A0(void* pObject);   // 0x00000001403264A0
struct Owner_140FA7000_140FA6480;
void sub_0000000140FA6480(Owner_140FA7000_140FA6480* pOwner);   // 0x0000000140FA6480

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

struct Registered_140FA60C0
{
    Registered_140FA60C0()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0F048;
            if (!nKey)
                nKey = sub_0000000140FA34E0(this);
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0F040, this);
        }
    }
};

struct Base_140FA2E70
{
    const void* pVtbl;                // 0x00

    Base_140FA2E70(int nKind);   // 0x0000000140FA2E70
};
extern int g_0000000142621CF0;   // 0x0000000142621CF0

struct Object_140FA60C0 : Registered_140FA60C0, Base_140FA2E70
{
    char pad008[0x140 - 0x8];
    Transform_14104E650 t140;               // 0x140
    char pad1B0[0x1E8 - 0x1B0];
    void* p1E8;                             // 0x1E8
    char pad1F0[0x216 - 0x1F0];
    short n216;                             // 0x216
    void* p218;                             // 0x218
    void* p220;                             // 0x220
    void* p228;                             // 0x228
    void* p230;                             // 0x230
    void* p238;                             // 0x238
    void* p240;                             // 0x240

    Object_140FA60C0();
};

// 0x0000000140FA60C0
Object_140FA60C0::Object_140FA60C0()
    : Base_140FA2E70(g_0000000142621CF0)
{
    sub_000000014104E650(&t140);
    pVtbl = g_00000001417B7978;
    *(const void* volatile*)&t140.pVtbl = g_00000001417B7A10;
    p1E8 = nullptr;
    n216 = 0;
    p218 = nullptr;
    p220 = nullptr;
    p228 = nullptr;
    p230 = nullptr;
    p238 = nullptr;
    p240 = nullptr;
    Call_140FA60C0 tCall;
    tCall.pfnInvoke = sub_0000000140FA6480;
    tCall.pCallback = (Owner_140FA7000_140FA6480*)sub_00000001403264A0(this);
    Guard_140FA60C0 tGuard;
    sub_000000014093E9A0(&tGuard, &g_0000000141EBB628);
    Index_140F0F2C0 tIndex;
    sub_0000000140F0F2C0((Array_140F0F2C0*)&g_0000000141EBB618, &tIndex, (const Delegate_140F0F2C0*)&tCall);
    _mm_mfence();
    _InterlockedExchange(tGuard.pLock, 0);
}
