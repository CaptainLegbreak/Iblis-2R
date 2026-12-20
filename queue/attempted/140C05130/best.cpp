struct State_140C05130
{
    int nResult;                        // 0x00
    char aUnk04[0x3C];
    int nMode;                          // 0x40
    char aUnk44[0x1B8 - 0x44];
    int bBusy;                          // 0x1B8
};

struct Context_140C05130
{
    char aUnk000000[0x5085A0];
    State_140C05130 tState;             // 0x5085A0
};

Context_140C05130* sub_0000000140C062C0();   // 0x0000000140C062C0

// Maps the context's mode (0 to 5) to a result, stores it and returns it; a busy context or an unknown mode gives 4.
// 0x0000000140C05130
int sub_0000000140C05130()
{
    State_140C05130* pState = &sub_0000000140C062C0()->tState;
    if (pState->bBusy)
    {
        pState->nResult = 4;
        return 4;
    }
    switch (pState->nMode)
    {
    case 0:
        pState->nResult = 0;
        return 0;
    case 3:
        pState->nResult = 3;
        return 3;
    case 2:
        pState->nResult = 2;
        return 2;
    case 1:
        pState->nResult = 1;
        return 1;
    case 5:
        pState->nResult = 5;
        return 5;
    case 4:
    default:
        pState->nResult = 4;
        return 4;
    }
}
