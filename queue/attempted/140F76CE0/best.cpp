// Constructor of a resource object: the common base (kind 0x8000000E, id -1, owner, its device, two arguments and a
// pointer to the derived state), then the derived vtable and its zeroed state with two element slots.
extern char g_00000001417320E0[];   // 0x00000001417320E0
extern char g_00000001417B18E0[];   // 0x00000001417B18E0

struct Owner_140F76CE0
{
    void* p00;
    void* pDevice;                      // 0x08
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

struct Slot_140F76CE0
{
    void* aData[2];
};

struct Tail_140F76CE0
{
    void* p00;
    void* p08;
    Tail_140F76CE0() : p00(0), p08(0) {}
};

struct State_140F76CE0
{
    int n00;                            // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    int n50;                            // 0x50
    void* p58;                          // 0x58
    Tail_140F76CE0* pTail;              // 0x60
    Slot_140F76CE0 aSlots[2];           // 0x68

    State_140F76CE0(Tail_140F76CE0* pTail) : n00(0), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0), p40(0), p48(0), n50(0), p58(0), pTail(pTail)
    {
        for (int i = 0; i < 2; ++i)
            sub_00000001403264A0(&aSlots[i]);
    }
};

struct Base_140F76CE0
{
    const char* volatile pVtbl;         // 0x00
    unsigned int nKind;                 // 0x08
    void* pArg2;                        // 0x10
    State_140F76CE0* pState;            // 0x18
    Owner_140F76CE0* pOwner;            // 0x20
    int nId;                            // 0x28
    void* pArg1;                        // 0x30
    void* pDevice;                      // 0x38

    Base_140F76CE0(Owner_140F76CE0* pOwner, void* pArg1, void* pArg2, State_140F76CE0* pState)
        : nKind(0x8000000E), pArg2(pArg2), pState(pState), pOwner(pOwner), nId(-1), pArg1(pArg1),
          pDevice(pOwner ? pOwner->pDevice : 0)
    {
        pVtbl = g_00000001417320E0;
    }
};

struct Typed_140F76CE0 : Base_140F76CE0
{
    Typed_140F76CE0(Owner_140F76CE0* pOwner, void* pArg1, void* pArg2, State_140F76CE0* pState)
        : Base_140F76CE0(pOwner, pArg1, pArg2, pState)
    {
        pVtbl = g_00000001417B18E0;
    }
};

struct Object_140F76CE0 : Typed_140F76CE0
{
    State_140F76CE0 tState;             // 0x40
    void* pC8;                          // 0xC8
    void* pD0;                          // 0xD0
    Tail_140F76CE0 tTail;               // 0xD8

    Object_140F76CE0(Owner_140F76CE0* pOwner, void* pArg1, void* pArg2);
};

// 0x0000000140F76CE0
Object_140F76CE0::Object_140F76CE0(Owner_140F76CE0* pOwner, void* pArg1, void* pArg2)
    : Typed_140F76CE0(pOwner, pArg1, pArg2, &tState), tState(&tTail), pC8(0), pD0(0)
{
    tState.p48 = 0;
}
