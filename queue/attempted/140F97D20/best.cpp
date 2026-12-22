// iblis: std:c++17
#include <atomic>
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct sub_0000000140F14C40_Guard
{
    long volatile* pLock;
};
void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0

struct Delegate_140F0F2C0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};

struct Index_140F0F2C0
{
    int nIndex;
};

struct Array_140F0F2C0
{
    Delegate_140F0F2C0* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
Index_140F0F2C0* sub_0000000140F0F2C0(Array_140F0F2C0* pArray, Index_140F0F2C0* pIndex, const Delegate_140F0F2C0* pDelegate);   // 0x0000000140F0F2C0

// An event: its handlers and the spin lock that guards them.
struct Event_140F97D20
{
    Array_140F0F2C0 tHandlers;              // 0x00
    long volatile nLock;                    // 0x10
};

struct sub_00000001407EBCF0_Obj
{
    char pad000[0x138];
    Event_140F97D20 tTickEvent;             // 0x138
};
extern sub_00000001407EBCF0_Obj* g_0000000141DEA0B8;   // 0x0000000141DEA0B8

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_00000001407FEB20(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001407FEB20

extern const char g_00000001417B6728[];   // 0x00000001417B6728
extern const char g_00000001417BD020[];   // 0x00000001417BD020
extern const char g_00000001417BC258[];   // 0x00000001417BC258

struct Object_140F97D20
{
    const void* pVtbl;                      // 0x00
    std::atomic<int> n08;                      // 0x08
    std::atomic<int> n0C;                      // 0x0C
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

        __forceinline void InitBase()
        {
            pVtbl = g_00000001417BD020;
            p30 = nullptr;
            p38 = nullptr;
            n6F = 0;
            p70 = nullptr;
            n78 = 0;
            b80 = false;
            p88 = nullptr;
            p90 = nullptr;
            Delegate_140F0F2C0 tDelegate;
            tDelegate.pfnCall = (void (*)(void*))sub_00000001407FEB20;
            tDelegate.pObject = sub_00000001403264A0(this);
            sub_00000001407EBCF0_Obj* pGlobal = g_0000000141DEA0B8;
            sub_0000000140F14C40_Guard tGuard;
            sub_000000014093E9A0(&tGuard, (void*)&pGlobal->tTickEvent.nLock);
            Index_140F0F2C0 tIndex;
            sub_0000000140F0F2C0(&pGlobal->tTickEvent.tHandlers, &tIndex, &tDelegate);
            _mm_mfence();
            _InterlockedExchange(tGuard.pLock, 0);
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
// 0x0000000140F97D20
Object_140F97D20* sub_0000000140F97D20(Object_140F97D20* pThis)
{
    pThis->pVtbl = g_00000001417B6728;
    new (&pThis->n08) std::atomic<int>(0);
    new (&pThis->n0C) std::atomic<int>(0);
    pThis->p10 = nullptr;
    pThis->p18 = nullptr;
    pThis->pShared = nullptr;
    pThis->tMember.InitBase();
    pThis->tMember.pVtbl = g_00000001417BC258;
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
