// iblis: std:c++17
#include <atomic>
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct sub_0000000140E90910_Guard
{
    long volatile* pLock;
};
void sub_00000001408CD130(sub_0000000140E90910_Guard* pGuard, void* pMutex);   // 0x00000001408CD130
// iblis: differs the same objects under the type names this unit uses

struct Delegate_140E8AF90
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};

struct Index_140E8AF90
{
    int nIndex;
};

struct Array_140E8AF90
{
    Delegate_140E8AF90* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
Index_140E8AF90* sub_0000000140E8AF90(Array_140E8AF90* pArray, Index_140E8AF90* pIndex, const Delegate_140E8AF90* pDelegate);   // 0x0000000140E8AF90

// An event: its handlers and the spin lock that guards them.
struct Event_140F139F0
{
    Array_140E8AF90 tHandlers;              // 0x00
    long volatile nLock;                    // 0x10

    __forceinline void Add(const Delegate_140E8AF90& tDelegate)
    {
        sub_0000000140E90910_Guard tGuard;
        sub_00000001408CD130(&tGuard, (void*)&nLock);
        Index_140E8AF90 tIndex;
        sub_0000000140E8AF90(&tHandlers, &tIndex, &tDelegate);
        _mm_mfence();
        _InterlockedExchange(tGuard.pLock, 0);
    }
};

struct sub_000000014077ABD0_Obj
{
    char pad000[0x138];
    Event_140F139F0 tTickEvent;             // 0x138
};
extern sub_000000014077ABD0_Obj* g_0000000141CFAEB0;   // 0x0000000141CFAEB0

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_000000014078DA00(char* pThis, void* p2, void* p3, void* p4);   // 0x000000014078DA00

extern const char g_00000001416C91C8[];   // 0x00000001416C91C8
extern const char g_00000001416CFA48[];   // 0x00000001416CFA48
extern const char g_00000001416CEC78[];   // 0x00000001416CEC78

struct Object_140F139F0
{
    const void* pVtbl;                      // 0x00
    // The reference count. Atomic: 0x140F3A3A0 takes a use of what this constructor returns with `lock inc [rax+8]` at 0x140F3A4FC.
    std::atomic<int> n08;                   // 0x08
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* pShared;                          // 0x20
    struct Member
    {
        const void* pVtbl;                  // 0x28
        void* p30;                          // 0x30
        void* p38;                          // 0x38
        char a40[0x6F - 0x40];
        unsigned char n6F;                  // 0x6F
        void* p70;                          // 0x70
        int n78;                            // 0x78
        char a7C[0x80 - 0x7C];
        bool b80;                           // 0x80
        char a81[0x88 - 0x81];
        void* p88;                          // 0x88
        void* p90;                          // 0x90

        __forceinline void Init()
        {
            InitBase();
            pVtbl = g_00000001416CEC78;
        }
        __forceinline void InitBase()
        {
            for (int nOnce = 1; nOnce; --nOnce) {}   // non-original: an empty loop, no code; settles the order of the instructions
            pVtbl = g_00000001416CFA48;
            p30 = nullptr;
            p38 = nullptr;
            n6F = 0;
            p70 = nullptr;
            n78 = 0;
            b80 = false;
            p88 = nullptr;
            p90 = nullptr;
            Delegate_140E8AF90 tDelegate;
            tDelegate.pfnCall = (void (*)(void*))sub_000000014078DA00;
            tDelegate.pObject = sub_00000001402DCFB0(this);
            sub_000000014077ABD0_Obj* pGlobal = g_0000000141CFAEB0;
            pGlobal->tTickEvent.Add(tDelegate);
        }
    } tMember;                              // 0x28
    void* p98;                              // 0x98
    void* pA0;                              // 0xA0
    void* pA8;                              // 0xA8
    void* pB0;                              // 0xB0
    void* pB8;                              // 0xB8
    int nC0;                                // 0xC0
    char aC4[0xC8 - 0xC4];
    void* pC8;                              // 0xC8
    void* pD0;                              // 0xD0
    int nD8;                                // 0xD8
    char aDC[0xE0 - 0xDC];
    void* pE0;                              // 0xE0
    void* pE8;                              // 0xE8
    void* pF0;                              // 0xF0
    void* pF8;                              // 0xF8
    void* p100;                             // 0x100
    int n108;                               // 0x108
    int a10C[16];                           // 0x10C
    char a14C[0x150 - 0x14C];
    void* p150;                             // 0x150
    void* p158;                             // 0x158
    int n160;                               // 0x160
    char a164[0x168 - 0x164];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
};

// Constructor: sets up the member object, registers its tick handler with the global event under the event's lock,
// then clears the rest.
// 0x0000000140F139F0
Object_140F139F0* sub_0000000140F139F0(Object_140F139F0* pThis)
{
    pThis->pVtbl = g_00000001416C91C8;
    pThis->n08.store(0, std::memory_order_relaxed);
    pThis->n0C = 0;
    pThis->p10 = nullptr;
    pThis->p18 = nullptr;
    pThis->pShared = nullptr;
    pThis->tMember.Init();
    pThis->p98 = nullptr;
    pThis->pA0 = nullptr;
    pThis->pA8 = nullptr;
    pThis->pB0 = nullptr;
    pThis->pB8 = nullptr;
    pThis->pC8 = nullptr;
    pThis->pD0 = nullptr;
    pThis->pE0 = nullptr;
    pThis->pE8 = nullptr;
    pThis->pF0 = nullptr;
    pThis->pF8 = nullptr;
    pThis->p100 = nullptr;
    pThis->nC0 = 0;
    pThis->nD8 = 0;
    pThis->n108 = 0;
    memset(pThis->a10C, 0, sizeof(pThis->a10C));
    pThis->p150 = nullptr;
    pThis->p158 = nullptr;
    pThis->n160 = 0;
    pThis->p168 = nullptr;
    pThis->p170 = nullptr;
    return pThis;
}
