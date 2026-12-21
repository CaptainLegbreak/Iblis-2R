// Marks the owner dirty, replaces its 0xB8-byte state object with a fresh one (kind 0x14, two empty strings),
// deletes the old one and resets the counter at 0x50.
#include "D2R/BlzString.h"

struct IState_140C70BC0
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_0000000141791680[];   // 0x0000000141791680

struct StateBase_140C70BC0
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    int n28;                        // 0x28

    StateBase_140C70BC0(int nNewKind) : nKind(nNewKind), p10(0), p18(0), p20(0), n28(0) {}
};

// the class whose vtable is at 0x141791680: the vtable is set before the members below are constructed
struct StateVtbl_140C70BC0 : StateBase_140C70BC0
{
    StateVtbl_140C70BC0() : StateBase_140C70BC0(0x14) { pVtbl = g_0000000141791680; }
};

struct State_140C70BC0 : StateVtbl_140C70BC0
{
    String_140035890 sFirst;        // 0x30
    String_140035890 sSecond;       // 0x58
    char unk80[0xB0 - 0x80];
    void* pB0;                      // 0xB0

    State_140C70BC0() { pB0 = 0; }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140C70BC0
{
    char unk00[0x40];
    IState_140C70BC0* pState;       // 0x40
    bool bDirty;                    // 0x48
    char unk49[0x50 - 0x49];
    int nCounter;                   // 0x50

    void Reset();
};

// 0x0000000140C70BC0
void Owner_140C70BC0::Reset()
{
    bDirty = true;
    IState_140C70BC0* pNew = (IState_140C70BC0*)new State_140C70BC0;
    IState_140C70BC0* pOld = pState;
    pState = pNew;
    if (pOld)
        pOld->DeletingDestructor(1);
    nCounter = 0;
}
