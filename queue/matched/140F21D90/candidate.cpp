struct Unk1408DF570Quat
{
    float x, y, z, w;
};

typedef __declspec(align(16)) Unk1408DF570Quat Unk140950E60AlignedQuat;
extern Unk140950E60AlignedQuat g_0000000141C48F50;   // 0x0000000141C48F50

struct Matrix_140FCA380
{
    Unk1408DF570Quat aRows[4];
};

typedef __declspec(align(16)) Matrix_140FCA380 Store_140F46D30;
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

extern const char g_00000001416C61C0[];   // 0x00000001416C61C0

struct Transform_140FCA380
{
    const void* pVtbl;                  // 0x00
    Unk1408DF570Quat tRotation;         // 0x08
    Matrix_140FCA380 tMatrix;           // 0x18
    void* pFirst;                       // 0x58
    void* pSecond;                      // 0x60
    void* pThird;                       // 0x68
};

// Sets the vtable, the identity rotation and matrix, and clears the three pointers.
// 0x0000000140FCA380
static __declspec(noinline) Transform_140FCA380* sub_0000000140FCA380(Transform_140FCA380* pThis)
{
    pThis->pVtbl = g_00000001416C61C0;
    pThis->tRotation = g_0000000141C48F50;
    pThis->tMatrix.aRows[0] = g_0000000141FA2680.aRows[0];
    pThis->tMatrix.aRows[1] = g_0000000141FA2680.aRows[1];
    pThis->tMatrix.aRows[2] = g_0000000141FA2680.aRows[2];
    pThis->tMatrix.aRows[3] = g_0000000141FA2680.aRows[3];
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
struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FE18;   // 0x0000000141D1FE18
extern long long g_0000000141D1FE10;   // 0x0000000141D1FE10
extern void* g_00000001416CA370[];   // 0x00000001416CA370
extern void* g_00000001416CA408[];   // 0x00000001416CA408
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
long long sub_0000000140F1F1B0(void* pObject);   // 0x0000000140F1F1B0

struct Owner_140F22CD0_140F22150;
struct Guard_140F21D90 { long volatile* pLock; };
struct Call_140F21D90
{
    Owner_140F22CD0_140F22150* pCallback;
    void (* volatile pfnInvoke)(Owner_140F22CD0_140F22150* pOwner);
};
struct SharedLock_1408CD130;
extern SharedLock_1408CD130 g_0000000141DCC188;   // 0x0000000141DCC188
struct Event_140F24540;
extern Event_140F24540 g_0000000141DCC178;   // 0x0000000141DCC178
void sub_00000001408CD130(Guard_140F21D90* pGuard, void* pMutex);   // 0x00000001408CD130
// iblis: differs the guard is only constructed here (its returned pointer is unused) on the lock at g_141DCC188, which this unit reads as raw storage
struct Array_140E8AF90;
struct Index_140E8AF90 { unsigned char n; };
struct Delegate_140E8AF90;
Index_140E8AF90* sub_0000000140E8AF90(Array_140E8AF90* pArray, Index_140E8AF90* pIndex, const Delegate_140E8AF90* pDelegate);   // 0x0000000140E8AF90
void* sub_00000001402DCFB0(void* pObject);   // 0x00000001402DCFB0
struct Owner_140F22CD0_140F22150;
void sub_0000000140F22150(Owner_140F22CD0_140F22150* pOwner);   // 0x0000000140F22150

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

struct Registered_140F21D90
{
    Registered_140F21D90()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FE18;
            if (!nKey)
                nKey = sub_0000000140F1F1B0(this);
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FE10, this);
        }
    }
};

struct Base_140F1EB40
{
    const void* pVtbl;                // 0x00

    Base_140F1EB40(int nKind);   // 0x0000000140F1EB40
};
extern int g_0000000142532190;   // 0x0000000142532190

struct Object_140F21D90 : Registered_140F21D90, Base_140F1EB40
{
    char pad008[0x140 - 0x8];
    Transform_140FCA380 t140;               // 0x140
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

    Object_140F21D90();
};

// 0x0000000140F21D90
Object_140F21D90::Object_140F21D90()
    : Base_140F1EB40(g_0000000142532190)
{
    sub_0000000140FCA380(&t140);
    pVtbl = g_00000001416CA370;
    *(const void* volatile*)&t140.pVtbl = g_00000001416CA408;
    p1E8 = nullptr;
    n216 = 0;
    p218 = nullptr;
    p220 = nullptr;
    p228 = nullptr;
    p230 = nullptr;
    p238 = nullptr;
    p240 = nullptr;
    Call_140F21D90 tCall;
    tCall.pfnInvoke = sub_0000000140F22150;
    tCall.pCallback = (Owner_140F22CD0_140F22150*)sub_00000001402DCFB0(this);
    Guard_140F21D90 tGuard;
    sub_00000001408CD130(&tGuard, &g_0000000141DCC188);
    Index_140E8AF90 tIndex;
    sub_0000000140E8AF90((Array_140E8AF90*)&g_0000000141DCC178, &tIndex, (const Delegate_140E8AF90*)&tCall);
    _mm_mfence();
    _InterlockedExchange(tGuard.pLock, 0);
}
