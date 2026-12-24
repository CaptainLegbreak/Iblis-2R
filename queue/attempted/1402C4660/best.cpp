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
int ReturnZero_1402C4660();   // 0x0000000140078600
void sub_0000000141318150(void* p1, void* p2, void* p3);   // 0x0000000141318150
void sub_0000000141318160();   // 0x0000000141318160
void sub_00000001413181D0();   // 0x00000001413181D0
struct sub_0000000141318290_Object;
int sub_0000000141318290(sub_0000000141318290_Object* pObject);   // 0x0000000141318290
void sub_00000001413182C0();   // 0x00000001413182C0
struct sub_0000000141318340Strc;
int sub_0000000141318340(sub_0000000141318340Strc* p);   // 0x0000000141318340

struct RefCountBase_1402C4660
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    RefCountBase_1402C4660() : nUses(1), nWeaks(1) {}

    void AddRef()
    {
        int n;
        do { n = nUses; } while (_InterlockedCompareExchange((long*)&nUses, n + 1, n) != n);
    }
    void Release()
    {
        if (_InterlockedExchangeAdd((long*)&nUses, -1) == 1)
        {
            (*reinterpret_cast<void (***)(RefCountBase_1402C4660*)>(this))[2](this);
            if (_InterlockedExchangeAdd((long*)&nWeaks, -1) - 1 == 0)
                (*reinterpret_cast<void (***)(RefCountBase_1402C4660*)>(this))[3](this);
        }
    }
};

extern char g_000000014162C020[];   // 0x000000014162C020
extern char g_0000000141645138[];   // 0x0000000141645138
struct RefCountObj_1402C4660 : RefCountBase_1402C4660
{
    void* pCallback;                        // 0x10
    RefCountObj_1402C4660()
    {
        pVtbl = g_000000014162C020;
        pCallback = g_0000000141645138;
    }
};

extern void* g_0000000141D26198;   // 0x0000000141D26198
extern RefCountBase_1402C4660* g_0000000141D261A0;   // 0x0000000141D261A0

// 0x00000001402C4660
void sub_00000001402C4660()
{
    void* pMemory = GetAllocator()->Allocate(0x18, 0x10);
    RefCountObj_1402C4660* pNew = pMemory ? new (pMemory) RefCountObj_1402C4660() : 0;
    if (pNew)
    {
        pNew->AddRef();
        pNew->AddRef();
    }
    RefCountBase_1402C4660* pOld = g_0000000141D261A0;
    g_0000000141D26198 = &pNew->pCallback;
    g_0000000141D261A0 = pNew;
    if (pOld)
        pOld->Release();
    if (pNew)
    {
        pNew->Release();
        pNew->Release();
    }
}
