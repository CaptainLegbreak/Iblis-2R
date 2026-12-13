struct Result_140C6E860
{
    int nStatus;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
void sub_0000000140C22B60(void* pSource, int nKind, Result_140C6E860* pResult);   // 0x0000000140C22B60

struct State_140C6E860
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    char _unk0x20[0x08];
    int n28;                                // 0x28
};

struct Object_140C6E860
{
    char _unk0x00[0x18];
    int nState;                             // 0x18
    char _unk0x1C[0x40 - 0x1C];
    State_140C6E860* pState;                // 0x40
};

// 0x0000000140C6E860
void sub_0000000140C6E860(Object_140C6E860* pThis, void* pSource, int nKind)
{
    Result_140C6E860 result;
    result.nStatus = 0;
    result.p08 = 0;
    result.p10 = 0;
    sub_0000000140C22B60(pSource, nKind, &result);
    pThis->pState->n28 = result.nStatus;
    pThis->pState->p10 = result.p08;
    pThis->pState->p18 = result.p10;
    if (nKind == 4 || result.nStatus != 0)
        pThis->nState = 3;
}
