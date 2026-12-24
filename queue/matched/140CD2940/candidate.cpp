#include "D2R/Allocator.h"
#include <new>

struct State_140CD2940
{
    bool bReady;                     // 0x00
    int nCount;                      // 0x04
    void* pFirst;                    // 0x08
    void* pSecond;                   // 0x10

    State_140CD2940() : bReady(false), nCount(0), pFirst(0), pSecond(0) {}
};

extern State_140CD2940* g_0000000141E759B0;   // 0x0000000141E759B0

// Returns the shared state, allocating it empty (0x18 bytes, 16-aligned) on first use.
// 0x0000000140CD2940
State_140CD2940* sub_0000000140CD2940()
{
    if (!g_0000000141E759B0)
    {
        State_140CD2940* pState = static_cast<State_140CD2940*>(GetAllocator()->Allocate(0x18, 0x10));
        if (pState)
            pState = new (pState) State_140CD2940();
        else
            pState = 0;
        g_0000000141E759B0 = pState;
    }
    return g_0000000141E759B0;
}
