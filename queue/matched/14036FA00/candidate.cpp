extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
inline void* operator new(unsigned long long, void* p) noexcept { return p; }

struct IAllocator;
struct IAllocatorVtbl
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator* pThis, unsigned long long nSize, unsigned long long nAlignment);   // 0x08
};
struct IAllocator
{
    const IAllocatorVtbl* pVtbl;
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

struct Obj_14023DF70;
struct Inventory;
Obj_14023DF70* sub_000000014023DF70();   // 0x000000014023DF70
void sub_000000014023DFE0(Inventory* self);   // 0x000000014023DFE0

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

extern const char g_00000001416461E8[]; // 0x00000001416461E8

// The control block of a shared pointer with a function deleter.
struct Control_14036FA00
{
    const void* vtbl;
    int nUses;
    int nWeaks;
    Obj_14023DF70* pObject;
    void (*pfnDeleter)(Inventory*);

    Control_14036FA00(Obj_14023DF70* p)
        : vtbl(g_00000001416461E8), nUses(1), nWeaks(1), pObject(p), pfnDeleter(sub_000000014023DFE0)
    {
    }
};

struct Owner_14036FA00
{
    void* unk00;
    Obj_14023DF70* pObject;                 // 0x08
    RefCount_00000001407D5F40* pControl;    // 0x10
};

// Creates a new inventory object and makes the owner's shared pointer hold it (deleted through 0x14023DFE0), dropping
// the previous one; returns the new object.
// 0x000000014036FA00
Obj_14023DF70* sub_000000014036FA00(Owner_14036FA00* pOwner)
{
    Obj_14023DF70* pObject = sub_000000014023DF70();
    IAllocator* pAllocator = GetAllocator();
    void* (*pfnAllocate)(IAllocator*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    void* pMemory = pfnAllocate(pAllocator, sizeof(Control_14036FA00), 0x10);
    Control_14036FA00* pControl = pMemory ? new (pMemory) Control_14036FA00(pObject) : 0;
    pOwner->pObject = pObject;
    RefCount_00000001407D5F40* pOld = pOwner->pControl;
    pOwner->pControl = (RefCount_00000001407D5F40*)pControl;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
    return pOwner->pObject;
}
