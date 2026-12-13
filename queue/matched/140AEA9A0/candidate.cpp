struct Source_140AEA9A0
{
    char _pad00[0x50];
    int nValue;                     // 0x50
};

struct State_140AEA9A0
{
    char _pad00[0x78];
    Source_140AEA9A0* pSource;      // 0x78
    int nValue;                     // 0x80
    char _pad84[0x04];
    char tBody[0x28];               // 0x88
    int nCount;                     // 0xB0
};

void sub_0000000140AEC6D0(Source_140AEA9A0* pSource, void* pBody, int nFlags, int* pError);   // 0x0000000140AEC6D0

// 0x0000000140AEA9A0
void sub_0000000140AEA9A0(State_140AEA9A0* pState, int* pError)
{
    if (*pError == 0x19)
    {
        *pError = 0;
    }
    else if (*pError > 0)
    {
        return;
    }
    pState->nValue = pState->pSource->nValue;
    pState->nCount = 0;
    sub_0000000140AEC6D0(pState->pSource, pState->tBody, 0, pError);
}
