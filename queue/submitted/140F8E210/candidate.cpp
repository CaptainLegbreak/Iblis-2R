struct D2Local_140F8E210
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

void sub_0000000140F8E4C0(D2Local_140F8E210* pThis);   // 0x0000000140F8E4C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140F8E210
bool sub_0000000140F8E210(D2Local_140F8E210* pThis)
{
    pThis->nFlags &= ~8;
    sub_0000000140F8E4C0(pThis);
    return true;
}
