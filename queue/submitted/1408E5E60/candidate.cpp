// Frees the owned entries of the global slot table in [nBegin, nEnd), then drops the shared handle
#include <intrin.h>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
static IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
static DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

__forceinline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct RefCount_14016E960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;
    long volatile nWeaks;
};

struct Handle_140C2B730
{
    void* pObject;
    RefCount_14016E960* pRef;

    void Reset()
    {
        RefCount_14016E960* pOld = pRef;
        pObject = nullptr;
        pRef = nullptr;
        if (pOld && _InterlockedDecrement(&pOld->nUses) == 0)
        {
            pOld->Destroy();
            const long nOld = _InterlockedExchangeAdd(&pOld->nWeaks, -1);
            if (nOld - 1 == 0)
                pOld->DeleteThis();
        }
    }
};

struct Slot_1408E5E60
{
    char aUnknown[0x118];
    bool bInUse;   // 0x118
};

extern Slot_1408E5E60* g_0000000141D603B0[];   // 0x0000000141D603B0
// iblis: differs the table holds pointers to these slots; the other units only take its address

struct Owner_1408E5E60
{
    char aUnknown0[0x18];
    int nBegin;                  // 0x18
    int nEnd;                    // 0x1C
    char aUnknown20[0x600];
    Handle_140C2B730 tHandle;    // 0x620

    void sub_00000001408E5E60();
};

// 0x00000001408E5E60
void Owner_1408E5E60::sub_00000001408E5E60()
{
    for (int i = nBegin; i < nEnd; ++i)
    {
        Slot_1408E5E60* pSlot = g_0000000141D603B0[i];
        g_0000000141D603B0[i] = nullptr;
        if (pSlot)
        {
            pSlot->bInUse = false;
            GetAllocator()->Free(pSlot);
        }
    }
    tHandle.Reset();
}
