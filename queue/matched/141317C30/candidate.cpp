// Gives the object at pThis a new shared callback table (make_shared from the default allocator, zeroed), drops
// the old one, and fills the table's eight entries.

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_0000000141631598[];   // 0x0000000141631598

int sub_0000000140078600();   // 0x0000000140078600
int ReturnZero_141317C30();   // 0x0000000140078600
void sub_0000000141318150(void* p1, void* p2, void* p3);   // 0x0000000141318150
void sub_0000000141318160();   // 0x0000000141318160
void sub_00000001413181D0();   // 0x00000001413181D0
struct sub_0000000141318290_Object;
int sub_0000000141318290(sub_0000000141318290_Object* pObject);   // 0x0000000141318290
void sub_00000001413182C0();   // 0x00000001413182C0
struct sub_0000000141318340Strc;
int sub_0000000141318340(sub_0000000141318340Strc* p);   // 0x0000000141318340

struct Callbacks_141317C30
{
    void* aEntries[10];   // 0x00
};

struct RefCountBase_141317C30
{
    const void* pVtbl;                      // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    RefCountBase_141317C30() : nUses(1), nWeaks(1) {}

    void Destroy() { (*reinterpret_cast<void (***)(RefCountBase_141317C30*)>(this))[2](this); }
    void DeleteThis() { (*reinterpret_cast<void (***)(RefCountBase_141317C30*)>(this))[3](this); }
};

struct RefCountObj_141317C30 : RefCountBase_141317C30
{
    union
    {
        Callbacks_141317C30 tValue;         // 0x10
    };
    RefCountObj_141317C30()
    {
        pVtbl = g_0000000141631598;
        new (&tValue) Callbacks_141317C30();
    }
    ~RefCountObj_141317C30() {}
};

struct Owner_141317C30
{
    unsigned char pad0x0[0x18];
    Callbacks_141317C30* pCallbacks;        // 0x18
    RefCountBase_141317C30* pRep;           // 0x20
};

// 0x0000000141317C30
void sub_0000000141317C30(Owner_141317C30* pThis)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_141317C30), 0x10);
    RefCountObj_141317C30* pNew = pMemory ? new (pMemory) RefCountObj_141317C30() : 0;
    RefCountBase_141317C30* pOld = pThis->pRep;
    pThis->pCallbacks = &pNew->tValue;
    pThis->pRep = pNew;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
    Callbacks_141317C30* pCallbacks = pThis->pCallbacks;
    pCallbacks->aEntries[0] = (void*)&sub_0000000140078600;
    pCallbacks->aEntries[1] = (void*)&sub_0000000141318150;
    pCallbacks->aEntries[2] = (void*)&ReturnZero_141317C30;
    pCallbacks->aEntries[3] = (void*)&sub_0000000141318160;
    pCallbacks->aEntries[4] = (void*)&sub_00000001413181D0;
    pCallbacks->aEntries[5] = (void*)&sub_0000000141318290;
    pCallbacks->aEntries[6] = (void*)&sub_00000001413182C0;
    pCallbacks->aEntries[7] = (void*)&sub_0000000141318340;
}
