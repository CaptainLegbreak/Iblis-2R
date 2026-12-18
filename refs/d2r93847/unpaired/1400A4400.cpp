// Clears the two flag bytes at +0x1585 of the state 0x1400A8650 returns, unless the context's flag at +0x10 is set.

struct sub_00000001400A4400_Context
{
    char _unk0x00[0x10];
    bool bFlag;                                      // +0x10
};

struct sub_00000001400A4400_State
{
    char _unk0x0000[0x1585];
    bool bFlag0x1585;                                // +0x1585
    bool bFlag0x1586;                                // +0x1586
};

sub_00000001400A4400_State* sub_00000001400A8650();   // 0x00000001400A8650

// 0x00000001400A4400
bool sub_00000001400A4400(sub_00000001400A4400_Context* pContext)
{
    if (!pContext->bFlag)
    {
        sub_00000001400A4400_State* pState = sub_00000001400A8650();
        pState->bFlag0x1585 = false;
        pState->bFlag0x1586 = false;
    }

    return false;
}
