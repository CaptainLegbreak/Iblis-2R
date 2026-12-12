struct Source_00000001409F4480
{
    char aPad000[0x28];
    void* p28;                              // +0x28
    void* p30;                              // +0x30
    void* p38;                              // +0x38
};

struct Owner_00000001409F4480
{
    char aPad000[0x240];
    int n240;                               // +0x240
    void* p248;                             // +0x248
    char aPad250[0x48];
    Source_00000001409F4480* p298;                // +0x298
};

struct State_00000001409F4480
{
    Owner_00000001409F4480* pOwner;               // +0x00
    char aPad08[0x10];
    void* p18;                              // +0x18
    void* p20;                              // +0x20
    int n28;                                // +0x28
    void* p30;                              // +0x30
};

// 0x00000001409F4480
int sub_00000001409F4480(State_00000001409F4480* pState)
{
    Owner_00000001409F4480* pOwner = pState->pOwner;
    Source_00000001409F4480* pSource = pOwner->p298;
    pState->n28 = pOwner->n240;
    pState->p30 = pOwner->p248;
    pState->p20 = pSource->p28;
    pState->p18 = pSource->p30;
    return 0;
}
