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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

struct Project_140CA0F80;

extern void* g_0000000141E12878;   // 0x0000000141E12878
extern void* g_0000000141E12880;   // 0x0000000141E12880
extern void* g_0000000141E12888;   // 0x0000000141E12888
extern void* g_0000000141E12328;   // 0x0000000141E12328
extern void* g_0000000141E12870;   // 0x0000000141E12870
extern void* g_0000000141EDAD88;   // 0x0000000141EDAD88
extern Project_140CA0F80* g_0000000141EDA030;   // 0x0000000141EDA030
extern Project_140CA0F80* g_0000000141EDA038;   // 0x0000000141EDA038

void sub_0000000140CA0F80(Project_140CA0F80* pProject);   // 0x0000000140CA0F80

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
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

inline void ReleaseProject(Project_140CA0F80*& pProject)
{
    if (pProject)
    {
        sub_0000000140CA0F80(pProject);
        pProject = nullptr;
    }
}

// 0x0000000140150DE0
void sub_0000000140150DE0()
{
    if (!g_0000000141E12878)
        return;

    D2_ASSERT(g_0000000141E12880);
    D2_ASSERT(g_0000000141E12888);
    D2_ASSERT(g_0000000141E12328);
    if (g_0000000141E12870)
    {

        FreeAndClear(g_0000000141E12878);
        FreeAndClear(g_0000000141E12880);
        FreeAndClear(g_0000000141E12888);
        FreeAndClear(g_0000000141E12328);
        FreeAndClear(g_0000000141E12870);
        g_0000000141EDAD88 = nullptr;
        ReleaseProject(g_0000000141EDA030);
        ReleaseProject(g_0000000141EDA038);
        return;
    }
    D2_ASSERT(false);
}
