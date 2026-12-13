struct sub_0000000140F6BED0_Pair
{
    void* pFirst;
    void* pSecond;
};

struct sub_0000000140F6BED0_State
{
    int nState;
    void* apSlots[8];
    void* pBuffer;
    int nBuffer;
    void* pExtra;
    sub_0000000140F6BED0_Pair* pPair;
    int nWidth;
    int nHeight;
    unsigned char pad70[8];
    sub_0000000140F6BED0_Pair pair;
};

// 0x0000000140F6BED0
sub_0000000140F6BED0_State* sub_0000000140F6BED0(sub_0000000140F6BED0_State* pState, const int* pWidth, const int* pHeight)
{
    pState->nState = 0;
    pState->pPair = &pState->pair;
    pState->pPair->pFirst = nullptr;
    pState->pPair->pSecond = nullptr;
    pState->pBuffer = nullptr;
    pState->nBuffer = 0;
    pState->pExtra = nullptr;
    pState->nWidth = *pWidth;
    pState->nHeight = *pHeight;
    for (int i = 0; i < 8; ++i)
        pState->apSlots[i] = nullptr;
    pState->nState = 3;
    return pState;
}
