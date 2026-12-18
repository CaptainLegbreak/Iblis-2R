struct sub_000000014088D3D0_Self
{
    char _unk0x00[0x459];
    bool bState459;                                  // +0x459
    char _unk0x45A[0x12E];
    bool bEnabled;                                   // +0x588
};

bool sub_0000000140077E10();   // 0x0000000140077E10

// 0x000000014088D3D0
void sub_000000014088D3D0(sub_000000014088D3D0_Self* pSelf, bool bEnabled)
{
    pSelf->bEnabled = bEnabled;
    if (bEnabled && !sub_0000000140077E10())
    {
        pSelf->bState459 = false;
    }
}
