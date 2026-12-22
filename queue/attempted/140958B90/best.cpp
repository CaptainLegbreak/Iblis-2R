// 0x0000000140958B90  frees the owned entries of the global slot table in [nBegin, nEnd), then drops the shared handle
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
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

__forceinline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}

struct RefCount_1401AC2B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;
    long volatile nWeaks;
};

struct Handle_140CA7240
{
    void* pObject;
    RefCount_1401AC2B0* pRef;

    void Reset()
    {
        RefCount_1401AC2B0* pOld = pRef;
        pObject = nullptr;
        pRef = nullptr;
        if (pOld && _InterlockedDecrement(&pOld->nUses) == 0)
        {
            pOld->Destroy();
            if (_InterlockedDecrement(&pOld->nWeaks) == 0)
                pOld->DeleteThis();
        }
    }
};

struct Slot_140958B90
{
    char aUnknown[0x118];
    bool bInUse;   // 0x118
};

extern Slot_140958B90* g_0000000141E4F660[];   // 0x0000000141E4F660

struct Owner_140958B90
{
    char aUnknown0[0x18];
    int nBegin;                  // 0x18
    int nEnd;                    // 0x1C
    char aUnknown20[0x600];
    Handle_140CA7240 tHandle;    // 0x620

    void sub_0000000140958B90();
};

// 0x0000000140958B90
void Owner_140958B90::sub_0000000140958B90()
{
    for (int i = nBegin; i < nEnd; ++i)
    {
        Slot_140958B90* pSlot = g_0000000141E4F660[i];
        g_0000000141E4F660[i] = nullptr;
        if (pSlot)
        {
            pSlot->bInUse = false;
            GetAllocator()->Free(pSlot);
        }
    }
    tHandle.Reset();
}
