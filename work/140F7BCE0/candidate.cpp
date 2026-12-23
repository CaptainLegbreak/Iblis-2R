extern float g_00000001426219F0;   // 0x00000001426219F0
extern float g_0000000142068548;   // 0x0000000142068548
extern void* g_00000001417BBEF0[];   // 0x00000001417BBEF0

struct Vec4_1410449D0
{
    float x, y, z, w;
};

struct Object_1410449D0
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    Vec4_1410449D0 tFirst;                  // 0x48
    Vec4_1410449D0 tSecond;                 // 0x58
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    volatile int n7C;                       // 0x7C
};

// The verified constructor's body, written as a function that belongs to this unit.
// 0x00000001410449D0
static __declspec(noinline) Object_1410449D0* sub_00000001410449D0(Object_1410449D0* pThis)
{
    pThis->p08 = 0;
    pThis->n10 = 1;
    pThis->p18 = 0;
    pThis->p20 = 0;
    pThis->p28 = 0;
    pThis->p30 = 0;
    pThis->p38 = 0;
    pThis->p40 = 0;
    pThis->pVtbl = g_00000001417BBEF0;
    const float fFirst = g_00000001426219F0;
    pThis->tFirst.x = fFirst;
    pThis->tFirst.y = fFirst;
    pThis->tFirst.z = fFirst;
    pThis->tFirst.w = fFirst;
    const float fSecond = g_0000000142068548;
    pThis->tSecond.x = fSecond;
    pThis->tSecond.y = fSecond;
    pThis->tSecond.z = fSecond;
    pThis->tSecond.w = fSecond;
    pThis->p68 = 0;
    pThis->p70 = 0;
    pThis->n78 = 0;
    pThis->n7C = 0;
    return pThis;
}

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0EEF0;   // 0x0000000141E0EEF0
extern long long g_0000000141E0EEE8;   // 0x0000000141E0EEE8
extern void* g_00000001417B3338[];   // 0x00000001417B3338
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60
struct ClassInfo;
ClassInfo* sub_0000000140F7D860(char* pObject);   // 0x0000000140F7D860

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

struct Registered_140F7E980
{
    Registered_140F7E980()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141E0EEF0;
            if (!nKey)
                nKey = ((long long)sub_0000000140F7D860((char*)this));
            sub_00000001407EEF60(nullptr, (void*)nKey, (void*)g_0000000141E0EEE8, this);
        }
    }
};

struct Base_140FA2E70
{
    const void* pVtbl;                // 0x00

    Base_140FA2E70(int nKind);   // 0x0000000140FA2E70
};
extern int g_0000000142621C98;   // 0x0000000142621C98

struct Event_140944480;
struct Delegate_140944480
{
    void* pOwner;                           // 0x00
    void (* volatile pfnInvoke)(void* pOwner);        // 0x08
};
Event_140944480* sub_0000000140944480(Event_140944480* pThis, const Delegate_140944480* pHandler);   // 0x0000000140944480
void* sub_00000001403264A0(void* pObject);   // 0x00000001403264A0
struct Object_140F7EE30;
struct Arg_140F7EE30;
void sub_0000000140F7EE30(Object_140F7EE30* pThis, Arg_140F7EE30* pArg);   // 0x0000000140F7EE30

struct Array_140F7E980
{
    void* pData;
    unsigned int nCount;
    unsigned int nCapacity;
    Array_140F7E980() : pData(nullptr), nCount(0), nCapacity(0) {}
};

struct Middle_140F7E980 : Base_140FA2E70
{
    Middle_140F7E980() : Base_140FA2E70(g_0000000142621C98) { pVtbl = g_00000001417B3338; }
};

struct Object_140F7E980 : Registered_140F7E980, Middle_140F7E980
{
    char pad008[0x148 - 0x8];
    Array_140F7E980 t148;                   // 0x148
    Object_1410449D0 t158;                  // 0x158, its event at +0x68
    Object_1410449D0 t1D8;                  // 0x1D8
    void* p258;                             // 0x258
    void* p260;                             // 0x260
    void* p268;                             // 0x268
    void* p270;                             // 0x270
    void* p278;                             // 0x278
    bool b280;                              // 0x280
    void* p288;                             // 0x288
    void* p290;                             // 0x290
    int n298;                               // 0x298
    volatile int n29C;                               // 0x29C
    void* p2A0;                             // 0x2A0
    void* p2A8;                             // 0x2A8
    int n2B0;                               // 0x2B0
    volatile int n2B4;                               // 0x2B4

    Object_140F7E980();
};

// 0x0000000140F7BCE0
Object_140F7E980::Object_140F7E980()
{
    sub_00000001410449D0(&t158);
    sub_00000001410449D0(&t1D8);
    p258 = nullptr;
    p260 = nullptr;
    p268 = nullptr;
    p270 = nullptr;
    b280 = false;
    p288 = nullptr;
    p290 = nullptr;
    p278 = nullptr;
    n298 = 0;
    n29C = 0;
    p2A0 = nullptr;
    p2A8 = nullptr;
    n2B0 = 0;
    n2B4 = 0;
    Delegate_140944480 tHandler;
    tHandler.pfnInvoke = (void (*)(void*))sub_0000000140F7EE30;
    tHandler.pOwner = sub_00000001403264A0(this);
    sub_0000000140944480((Event_140944480*)&t158.p68, &tHandler);
}
