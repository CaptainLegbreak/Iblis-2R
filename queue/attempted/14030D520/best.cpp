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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern void* g_000000014171D658[];   // 0x000000014171D658

int sub_0000000140087430();   // 0x0000000140087430
int ReturnZero_14030D520();   // 0x0000000140087430
void sub_00000001413A6E90(void* p1, void* p2, void* p3);   // 0x00000001413A6E90
void sub_00000001413A6EA0();   // 0x00000001413A6EA0
void sub_00000001413A6F10();   // 0x00000001413A6F10
struct sub_00000001413A6FD0_Object;
int sub_00000001413A6FD0(sub_00000001413A6FD0_Object* pObject);   // 0x00000001413A6FD0
void sub_00000001413A7000();   // 0x00000001413A7000
struct sub_00000001413A7080Strc;
int sub_00000001413A7080(sub_00000001413A7080Strc* p);   // 0x00000001413A7080

struct RefCountBase_14030D520
{
    const void* pVtbl;                      // 0x00
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
    RefCountBase_14030D520() : nUses(1), nWeaks(1) {}

    void AddRef()
    {
        int n;
        do { n = nUses; } while (_InterlockedCompareExchange((long*)&nUses, n + 1, n) != n);
    }
    void Release()
    {
        if (_InterlockedExchangeAdd((long*)&nUses, -1) == 1)
        {
            (*reinterpret_cast<void (***)(RefCountBase_14030D520*)>(this))[2](this);
            if (_InterlockedExchangeAdd((long*)&nWeaks, -1) - 1 == 0)
                (*reinterpret_cast<void (***)(RefCountBase_14030D520*)>(this))[3](this);
        }
    }
};

extern char g_00000001417187A8[];   // 0x00000001417187A8
extern char g_0000000141731728[];   // 0x0000000141731728
struct RefCountObj_14030D520 : RefCountBase_14030D520
{
    void* pCallback;                        // 0x10
    RefCountObj_14030D520()
    {
        pVtbl = g_00000001417187A8;
        pCallback = g_0000000141731728;
    }
};

extern void* g_0000000141E15428;   // 0x0000000141E15428
extern RefCountBase_14030D520* g_0000000141E15430;   // 0x0000000141E15430

// 0x000000014030D520
void sub_000000014030D520()
{
    void* pMemory = GetAllocator()->Allocate(0x18, 0x10);
    RefCountObj_14030D520* pNew = pMemory ? new (pMemory) RefCountObj_14030D520() : 0;
    if (pNew)
    {
        pNew->AddRef();
        pNew->AddRef();
    }
    RefCountBase_14030D520* pOld = g_0000000141E15430;
    g_0000000141E15428 = &pNew->pCallback;
    g_0000000141E15430 = pNew;
    if (pOld)
        pOld->Release();
    if (pNew)
    {
        pNew->Release();
        pNew->Release();
    }
}
