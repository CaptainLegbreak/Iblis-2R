struct Source_0000000140981870
{
    char aPad000[0x28];
    void* p28;                              // +0x28
    void* p30;                              // +0x30
    void* p38;                              // +0x38
};

struct Owner_0000000140981870
{
    char aPad000[0x240];
    int n240;                               // +0x240
    void* p248;                             // +0x248
    char aPad250[0x48];
    Source_0000000140981870* p298;                // +0x298
};

struct State_0000000140981870
{
    Owner_0000000140981870* pOwner;               // +0x00
    char aPad08[0x10];
    void* p18;                              // +0x18
    void* p20;                              // +0x20
    int n28;                                // +0x28
    void* p30;                              // +0x30
};

// 0x0000000140981870
int sub_0000000140981870(State_0000000140981870* pState)
{
    Owner_0000000140981870* pOwner = pState->pOwner;
    Source_0000000140981870* pSource = pOwner->p298;
    pState->n28 = pOwner->n240;
    pState->p30 = pOwner->p248;
    pState->p20 = pSource->p28;
    pState->p18 = pSource->p30;
    return 0;
}
