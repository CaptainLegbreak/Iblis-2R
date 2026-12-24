struct D2Local_140F08AA0
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

void sub_0000000140F08AD0(D2Local_140F08AA0* pThis);   // 0x0000000140F08AD0

// 0x0000000140F08AA0
bool sub_0000000140F08AA0(D2Local_140F08AA0* pThis)
{
    pThis->nFlags &= ~8;
    sub_0000000140F08AD0(pThis);
    return true;
}
