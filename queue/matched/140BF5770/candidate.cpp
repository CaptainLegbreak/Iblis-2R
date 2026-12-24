// Marks the owner dirty, replaces its 0xB8-byte state object with a fresh one (kind 0x14, two empty strings),
// deletes the old one and resets the counter at 0x50.
#include "D2R/BlzString.h"

struct IState_140BF5770
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

extern const char g_00000001416A40D8[];   // 0x00000001416A40D8

struct StateBase_140BF5770
{
    const void* pVtbl;              // 0x00
    int nKind;                      // 0x08
    void* p10;                      // 0x10
    void* p18;                      // 0x18
    void* p20;                      // 0x20
    int n28;                        // 0x28

    StateBase_140BF5770(int nNewKind) : nKind(nNewKind), p10(0), p18(0), p20(0), n28(0) {}
};

// the class whose vtable is at 0x1416A40D8: the vtable is set before the members below are constructed
struct StateVtbl_140BF5770 : StateBase_140BF5770
{
    StateVtbl_140BF5770() : StateBase_140BF5770(0x14) { pVtbl = g_00000001416A40D8; }
};

struct State_140BF5770 : StateVtbl_140BF5770
{
    String_1400357E0 sFirst;        // 0x30
    String_1400357E0 sSecond;       // 0x58
    char unk80[0xB0 - 0x80];
    void* pB0;                      // 0xB0

    State_140BF5770() { pB0 = 0; }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

struct Owner_140BF5770
{
    char unk00[0x40];
    IState_140BF5770* pState;       // 0x40
    bool bDirty;                    // 0x48
    char unk49[0x50 - 0x49];
    int nCounter;                   // 0x50

    void Reset();
};

// 0x0000000140BF5770
void Owner_140BF5770::Reset()
{
    bDirty = true;
    IState_140BF5770* pNew = (IState_140BF5770*)new State_140BF5770;
    IState_140BF5770* pOld = pState;
    pState = pNew;
    if (pOld)
        pOld->DeletingDestructor(1);
    nCounter = 0;
}
