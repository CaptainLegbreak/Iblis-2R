extern int g_0000000141C48F60;   // 0x0000000141C48F60

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
inline void operator delete(void*, void*) {}

struct Flags_00000001408C1A20
{
    unsigned char nValue;                   // 0x00
    unsigned char bFirst : 1;               // 0x01
    unsigned char bSecond : 1;

    Flags_00000001408C1A20()
    {
        bFirst = 0;
        bSecond = 0;
        nValue = 0;
    }
};

struct State_00000001408C1A20
{
    void* pData;                            // 0x00
    void* pOwner;                           // 0x08
    int aCell[3];                           // 0x10
    char unk0x1C[0x28 - 0x1C];
    int n28;                                // 0x28
    char unk0x2C[0x30 - 0x2C];
    int n30;                                // 0x30
    Flags_00000001408C1A20 flags;           // 0x34
    unsigned char b36;                      // 0x36
    char unk0x37;
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    int aRange[6];                          // 0x58
};

// Resets the state: drops the owner, marks every cell invalid and clears the rest.
// 0x00000001408C1A20
void sub_00000001408C1A20(State_00000001408C1A20* pState)
{
    if (pState->pOwner)
    {
        pState->pOwner = nullptr;
        pState->pData = nullptr;
    }
    pState->aCell[0] = g_0000000141C48F60;
    pState->aCell[1] = g_0000000141C48F60;
    pState->aCell[2] = g_0000000141C48F60;
    pState->n28 = 0;
    pState->n30 = 0;
    pState->p38 = nullptr;
    pState->b36 = 0;
    pState->p40 = nullptr;
    pState->p48 = nullptr;
    new (&pState->flags) Flags_00000001408C1A20;
    pState->p50 = nullptr;
    pState->aRange[0] = g_0000000141C48F60;
    pState->aRange[1] = g_0000000141C48F60;
    pState->aRange[2] = g_0000000141C48F60;
    pState->aRange[3] = g_0000000141C48F60;
    pState->aRange[4] = g_0000000141C48F60;
    pState->aRange[5] = g_0000000141C48F60;
}
