// Frees five buffers of the client's tables when they are loaded and releases two projects.
#include "D2Assert.h"

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

struct Project_140C25470;

extern void* g_0000000141D235F8;   // 0x0000000141D235F8
extern void* g_0000000141D23600;   // 0x0000000141D23600
extern void* g_0000000141D23608;   // 0x0000000141D23608
extern void* g_0000000141D230A8;   // 0x0000000141D230A8
extern void* g_0000000141D235F0;   // 0x0000000141D235F0
extern void* g_0000000141DEBAE8;   // 0x0000000141DEBAE8
extern Project_140C25470* g_0000000141DEAD90;   // 0x0000000141DEAD90
extern Project_140C25470* g_0000000141DEAD98;   // 0x0000000141DEAD98

void sub_0000000140C25470(Project_140C25470* pProject);   // 0x0000000140C25470

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void FreeAndClear(void*& pMemory)
{
    void* pOld = pMemory;
    pMemory = nullptr;
    if (pOld)
        GetAllocator()->Free(pOld);
}

inline void ReleaseProject(Project_140C25470*& pProject)
{
    if (pProject)
    {
        sub_0000000140C25470(pProject);
        pProject = nullptr;
    }
}

// 0x0000000140125CA0
void sub_0000000140125CA0()
{
    if (!g_0000000141D235F8)
        return;

    D2_ASSERT(g_0000000141D23600);
    D2_ASSERT(g_0000000141D23608);
    D2_ASSERT(g_0000000141D230A8);
    if (g_0000000141D235F0)
    {

        FreeAndClear(g_0000000141D235F8);
        FreeAndClear(g_0000000141D23600);
        FreeAndClear(g_0000000141D23608);
        FreeAndClear(g_0000000141D230A8);
        FreeAndClear(g_0000000141D235F0);
        g_0000000141DEBAE8 = nullptr;
        ReleaseProject(g_0000000141DEAD90);
        ReleaseProject(g_0000000141DEAD98);
        return;
    }
    D2_ASSERT(false);
}
