struct D2Local_140F8CDD0
{
    char unk0x00[0x14];
    unsigned short nFlags;                  // 0x14
};

void sub_0000000140F8CE00(D2Local_140F8CDD0* pThis);   // 0x0000000140F8CE00

// 0x0000000140F8CDD0
bool sub_0000000140F8CDD0(D2Local_140F8CDD0* pThis)
{
    pThis->nFlags &= ~8;
    sub_0000000140F8CE00(pThis);
    return true;
}
