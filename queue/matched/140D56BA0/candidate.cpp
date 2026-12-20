#include "D2R/Allocator.h"
#include <new>

struct State_140D56BA0
{
    bool bReady;                     // 0x00
    int nCount;                      // 0x04
    void* pFirst;                    // 0x08
    void* pSecond;                   // 0x10

    State_140D56BA0() : bReady(false), nCount(0), pFirst(0), pSecond(0) {}
};

extern State_140D56BA0* g_0000000141F64C20;   // 0x0000000141F64C20

// Returns the shared state, allocating it empty (0x18 bytes, 16-aligned) on first use.
// 0x0000000140D56BA0
State_140D56BA0* sub_0000000140D56BA0()
{
    if (!g_0000000141F64C20)
    {
        State_140D56BA0* pState = static_cast<State_140D56BA0*>(GetAllocator()->Allocate(0x18, 0x10));
        if (pState)
            pState = new (pState) State_140D56BA0();
        else
            pState = 0;
        g_0000000141F64C20 = pState;
    }
    return g_0000000141F64C20;
}
