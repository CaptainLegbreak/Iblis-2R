struct Mode_1400A7CF0
{
    int nPrimary;                           // 0x00
    int nUnused;                            // 0x04
    int nSecondary;                         // 0x08
};

char* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs returns the global state block, which this function uses; the established void() drops it

// 0x00000001400A7CF0
void sub_00000001400A7CF0(void* pContext, const int* pMode)
{
    int nMode = *pMode;
    Mode_1400A7CF0* pState = reinterpret_cast<Mode_1400A7CF0*>(sub_000000014085BA30() + 0x15060);
    switch (nMode)
    {
    case 2:
        pState->nPrimary = 0;
        pState->nSecondary = 0;
        break;
    case 3:
        pState->nPrimary = 3;
        pState->nSecondary = 3;
        break;
    default:
        pState->nPrimary = 4;
        pState->nSecondary = 3;
        break;
    }
}
