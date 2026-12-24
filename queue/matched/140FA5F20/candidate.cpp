struct sub_0000000140FA5F20_Pair
{
    void* pFirst;
    void* pSecond;
};

struct sub_0000000140FA5F20_State
{
    float fSquared;
    float fInverse;
    sub_0000000140FA5F20_Pair tPair;
    char _18[0x10];
    int n28;
    int n2C;
    char _30[0x3C];
    int n6C;
};

// 0x0000000140FA5F20
void sub_0000000140FA5F20(sub_0000000140FA5F20_State* pState, float fValue, int nValue)
{
    pState->n28 = 0;
    pState->n2C = 0;
    pState->n6C = nValue;
    pState->fSquared = fValue * fValue;
    pState->fInverse = 1.0f / fValue;
    pState->tPair = {};
}
