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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern void* g_000000014171D658[];   // 0x000000014171D658

int sub_0000000140087430();   // 0x0000000140087430
int ReturnZero_1413A6970();   // 0x0000000140087430
void sub_00000001413A6E90(void* p1, void* p2, void* p3);   // 0x00000001413A6E90
void sub_00000001413A6EA0();   // 0x00000001413A6EA0
void sub_00000001413A6F10();   // 0x00000001413A6F10
struct sub_00000001413A6FD0_Object;
int sub_00000001413A6FD0(sub_00000001413A6FD0_Object* pObject);   // 0x00000001413A6FD0
void sub_00000001413A7000();   // 0x00000001413A7000
struct sub_00000001413A7080Strc;
int sub_00000001413A7080(sub_00000001413A7080Strc* p);   // 0x00000001413A7080

struct Callbacks_1413A6970
{
    void* aEntries[10];   // 0x00
};

struct RefCountBase_1413A6970
{
    const void* pVtbl;                      // 0x00
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    RefCountBase_1413A6970() : nUses(1), nWeaks(1) {}

    void Destroy() { (*reinterpret_cast<void (***)(RefCountBase_1413A6970*)>(this))[2](this); }
    void DeleteThis() { (*reinterpret_cast<void (***)(RefCountBase_1413A6970*)>(this))[3](this); }
};

struct RefCountObj_1413A6970 : RefCountBase_1413A6970
{
    union
    {
        Callbacks_1413A6970 tValue;         // 0x10
    };
    RefCountObj_1413A6970()
    {
        pVtbl = g_000000014171D658;
        new (&tValue) Callbacks_1413A6970();
    }
    ~RefCountObj_1413A6970() {}
};

struct Owner_1413A6970
{
    unsigned char pad0x0[0x18];
    Callbacks_1413A6970* pCallbacks;        // 0x18
    RefCountBase_1413A6970* pRep;           // 0x20
};

// 0x00000001413A6970
void sub_00000001413A6970(Owner_1413A6970* pThis)
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCountObj_1413A6970), 0x10);
    RefCountObj_1413A6970* pNew = pMemory ? new (pMemory) RefCountObj_1413A6970() : 0;
    RefCountBase_1413A6970* pOld = pThis->pRep;
    pThis->pCallbacks = &pNew->tValue;
    pThis->pRep = pNew;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
    Callbacks_1413A6970* pCallbacks = pThis->pCallbacks;
    pCallbacks->aEntries[0] = (void*)&sub_0000000140087430;
    pCallbacks->aEntries[1] = (void*)&sub_00000001413A6E90;
    pCallbacks->aEntries[2] = (void*)&ReturnZero_1413A6970;
    pCallbacks->aEntries[3] = (void*)&sub_00000001413A6EA0;
    pCallbacks->aEntries[4] = (void*)&sub_00000001413A6F10;
    pCallbacks->aEntries[5] = (void*)&sub_00000001413A6FD0;
    pCallbacks->aEntries[6] = (void*)&sub_00000001413A7000;
    pCallbacks->aEntries[7] = (void*)&sub_00000001413A7080;
}
