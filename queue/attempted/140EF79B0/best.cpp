extern float g_0000000142531E90;   // 0x0000000142531E90
extern float g_0000000141F78F58;   // 0x0000000141F78F58
extern void* g_00000001416CE8E0[];   // 0x00000001416CE8E0

struct Vec4_140FC0700
{
    float x, y, z, w;
};

struct Object_140FC0700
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
    Vec4_140FC0700 tFirst;                  // 0x48
    Vec4_140FC0700 tSecond;                 // 0x58
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    volatile int n7C;                       // 0x7C
};

// The verified constructor's body, written as a function that belongs to this unit.
// 0x0000000140FC0700
static __declspec(noinline) Object_140FC0700* sub_0000000140FC0700(Object_140FC0700* pThis)
{
    pThis->p08 = 0;
    pThis->n10 = 1;
    pThis->p18 = 0;
    pThis->p20 = 0;
    pThis->p28 = 0;
    pThis->p30 = 0;
    pThis->p38 = 0;
    pThis->p40 = 0;
    pThis->pVtbl = g_00000001416CE8E0;
    const float fFirst = g_0000000142531E90;
    pThis->tFirst.x = fFirst;
    pThis->tFirst.y = fFirst;
    pThis->tFirst.z = fFirst;
    pThis->tFirst.w = fFirst;
    const float fSecond = g_0000000141F78F58;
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
struct Owner_14077DE40;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern long long g_0000000141D1FCB8;   // 0x0000000141D1FCB8
extern long long g_0000000141D1FCC8;   // 0x0000000141D1FCC8
extern void* g_00000001416C5D28[];   // 0x00000001416C5D28
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
struct ClassInfo;
ClassInfo* sub_0000000140EF9530(char* pObject);   // 0x0000000140EF9530

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

struct Registered_140EFA650
{
    Registered_140EFA650()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FCB8;
            if (!nKey)
                nKey = ((long long)sub_0000000140EF9530((char*)this));
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FCC8, this);
        }
    }
};

struct Base_140F1EB40
{
    const void* pVtbl;                // 0x00

    Base_140F1EB40(int nKind);   // 0x0000000140F1EB40
};
extern int g_0000000142532138;   // 0x0000000142532138

struct Event_1408D2B50;
struct Delegate_1408D2B50
{
    void* pOwner;                           // 0x00
    void (* volatile pfnInvoke)(void* pOwner);        // 0x08
};
Event_1408D2B50* sub_00000001408D2B50(Event_1408D2B50* pThis, const Delegate_1408D2B50* pHandler);   // 0x00000001408D2B50
void* sub_00000001402DCFB0(void* pObject);   // 0x00000001402DCFB0
struct Object_140EFAB00;
struct Arg_140EFAB00;
void sub_0000000140EFAB00(Object_140EFAB00* pThis, Arg_140EFAB00* pArg);   // 0x0000000140EFAB00

struct Array_140EFA650
{
    void* pData;
    unsigned int nCount;
    unsigned int nCapacity;
    Array_140EFA650() : pData(nullptr), nCount(0), nCapacity(0) {}
};

struct Middle_140EFA650 : Base_140F1EB40
{
    Middle_140EFA650() : Base_140F1EB40(g_0000000142532138) { pVtbl = g_00000001416C5D28; }
};

struct Object_140EFA650 : Registered_140EFA650, Middle_140EFA650
{
    char pad008[0x148 - 0x8];
    Array_140EFA650 t148;                   // 0x148
    Object_140FC0700 t158;                  // 0x158, its event at +0x68
    Object_140FC0700 t1D8;                  // 0x1D8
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

    Object_140EFA650();
};

// 0x0000000140EF79B0
Object_140EFA650::Object_140EFA650()
{
    sub_0000000140FC0700(&t158);
    sub_0000000140FC0700(&t1D8);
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
    Delegate_1408D2B50 tHandler;
    tHandler.pfnInvoke = (void (*)(void*))sub_0000000140EFAB00;
    tHandler.pOwner = sub_00000001402DCFB0(this);
    sub_00000001408D2B50((Event_1408D2B50*)&t158.p68, &tHandler);
}
