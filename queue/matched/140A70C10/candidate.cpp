struct Source_140A70C10
{
    char _pad00[0x50];
    int nValue;                     // 0x50
};

struct State_140A70C10
{
    char _pad00[0x78];
    Source_140A70C10* pSource;      // 0x78
    int nValue;                     // 0x80
    char _pad84[0x04];
    char tBody[0x28];               // 0x88
    int nCount;                     // 0xB0
};

void sub_0000000140A72940(Source_140A70C10* pSource, void* pBody, int nFlags, int* pError);   // 0x0000000140A72940

// 0x0000000140A70C10
void sub_0000000140A70C10(State_140A70C10* pState, int* pError)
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
    sub_0000000140A72940(pState->pSource, pState->tBody, 0, pError);
}
