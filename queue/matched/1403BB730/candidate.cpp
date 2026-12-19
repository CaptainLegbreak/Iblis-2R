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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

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

struct Obj_140284F60;
struct Inventory;
Obj_140284F60* sub_0000000140284F60();   // 0x0000000140284F60
void sub_0000000140284FD0(Inventory* self);   // 0x0000000140284FD0

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

extern const char g_0000000141732A70[]; // 0x0000000141732A70

// The control block of a shared pointer with a function deleter.
struct Control_1403BB730
{
    const void* vtbl;
    int nUses;
    int nWeaks;
    Obj_140284F60* pObject;
    void (*pfnDeleter)(Inventory*);

    Control_1403BB730(Obj_140284F60* p)
        : vtbl(g_0000000141732A70), nUses(1), nWeaks(1), pObject(p), pfnDeleter(sub_0000000140284FD0)
    {
    }
};

struct Owner_1403BB730
{
    void* unk00;
    Obj_140284F60* pObject;                 // 0x08
    RefCount_0000000140847080* pControl;    // 0x10
};

// Creates a new inventory object and makes the owner's shared pointer hold it (deleted through 0x140284FD0), dropping
// the previous one; returns the new object.
// 0x00000001403BB730
Obj_140284F60* sub_00000001403BB730(Owner_1403BB730* pOwner)
{
    Obj_140284F60* pObject = sub_0000000140284F60();
    IAllocator* pAllocator = GetAllocator();
    void* (*pfnAllocate)(IAllocator*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
    void* pMemory = pfnAllocate(pAllocator, sizeof(Control_1403BB730), 0x10);
    Control_1403BB730* pControl = pMemory ? new (pMemory) Control_1403BB730(pObject) : 0;
    pOwner->pObject = pObject;
    RefCount_0000000140847080* pOld = pOwner->pControl;
    pOwner->pControl = (RefCount_0000000140847080*)pControl;
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pOld->DeleteThis();
    }
    return pOwner->pObject;
}
